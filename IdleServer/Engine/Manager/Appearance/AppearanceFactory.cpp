#include "AppearanceFactory.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <map>
#include <set>
#include <vector>

#include <Engine/Manager/Server/ServerImageManager.h>
#include <Shared/Commons/Singleton.h>
#include <Shared/Helper/JsonHelper.h>

namespace Manager {

namespace {
const std::set<std::string> COLOR_FIELDS = { Domain::AppearanceCatalog::FIELD_SKIN_TONE, Domain::AppearanceCatalog::FIELD_EYE_COLOR, Domain::AppearanceCatalog::FIELD_HAIR_COLOR };

const std::map<std::string, std::vector<std::string>> FIELD_LAYERS = {
    { Domain::AppearanceCatalog::FIELD_BODY, { "legs", "torso", "arms" } },
    { Domain::AppearanceCatalog::FIELD_FACE, { "face" } },
    { Domain::AppearanceCatalog::FIELD_EARS, { "ears" } },
    { Domain::AppearanceCatalog::FIELD_NOSE, { "nose" } },
    { Domain::AppearanceCatalog::FIELD_EYES, { "eyes" } },
    { Domain::AppearanceCatalog::FIELD_MOUTH, { "mouth" } },
    { Domain::AppearanceCatalog::FIELD_HAIR, { "back", "front" } },
    { Domain::AppearanceCatalog::FIELD_BEARD, { "beard" } },
};

const std::set<std::string> OPTIONAL_LAYER_FIELDS = { Domain::AppearanceCatalog::FIELD_HAIR, Domain::AppearanceCatalog::FIELD_BEARD };
} // namespace

Domain::AppearanceCatalog AppearanceFactory::createCatalog( const std::string& appearancePath ) {
    std::cout << "AppearanceFactory::createCatalog" << std::endl;

    Domain::AppearanceCatalog catalog;

    Json::Value catalogJson = Helper::JsonHelper::loadJsonFile( appearancePath + "appearance.json" );

    for ( const std::string& field : Domain::AppearanceCatalog::fields() ) {
        const Json::Value& optionsJson = catalogJson[ field ];

        if ( !optionsJson.isArray() || optionsJson.empty() ) {
            std::cerr << "AppearanceFactory::createCatalog [EMPTY FIELD] '" << field << "' has no options" << std::endl;
            continue;
        }

        const bool needsColor = COLOR_FIELDS.count( field ) > 0;

        for ( const auto& optionJson : optionsJson ) {
            Domain::AppearanceOption option;
            option.setId( optionJson[ "id" ].asString() );
            option.setName( optionJson[ "name" ].asString() );
            option.setColor( optionJson[ "color" ].asString() );

            if ( option.id().empty() || option.name().empty() ) {
                std::cerr << "AppearanceFactory::createCatalog [INVALID OPTION] '" << field << "' option without id or name" << std::endl;
                continue;
            }

            if ( catalog.contains( field, option.id() ) ) {
                std::cerr << "AppearanceFactory::createCatalog [DUPLICATE OPTION] '" << field << "' already has '" << option.id() << "'" << std::endl;
                continue;
            }

            if ( needsColor && !isHexColor( option.color() ) ) {
                std::cerr << "AppearanceFactory::createCatalog [INVALID COLOR] '" << field << "' option '" << option.id() << "' needs a #rrggbb color" << std::endl;
                continue;
            }

            if ( !loadLayers( appearancePath, field, optionJson, option ) ) {
                continue;
            }

            catalog.addOption( field, option );
        }
    }

    loadSalonFields( catalogJson, catalog );

    return catalog;
}

bool AppearanceFactory::loadLayers( const std::string& appearancePath, const std::string& field, const Json::Value& optionJson, Domain::AppearanceOption& option ) {
    const auto fieldLayers = FIELD_LAYERS.find( field );
    const Json::Value& layersJson = optionJson[ "layers" ];

    if ( fieldLayers == FIELD_LAYERS.end() ) {
        if ( !layersJson.isNull() ) {
            std::cerr << "AppearanceFactory::createCatalog [UNEXPECTED LAYERS] '" << field << "' option '" << option.id() << "' is a palette entry and has no art" << std::endl;
            return false;
        }

        return true;
    }

    for ( const std::string& layer : layersJson.getMemberNames() ) {
        if ( std::find( fieldLayers->second.begin(), fieldLayers->second.end(), layer ) == fieldLayers->second.end() ) {
            std::cerr << "AppearanceFactory::createCatalog [UNKNOWN LAYER] '" << field << "' option '" << option.id() << "' has no layer '" << layer << "'" << std::endl;
            return false;
        }
    }

    const bool layersAreOptional = OPTIONAL_LAYER_FIELDS.count( field ) > 0;
    auto& imageManager = Commons::Singleton<Manager::ServerImageManager>::instance();

    for ( const std::string& layer : fieldLayers->second ) {
        if ( !layersJson.isMember( layer ) ) {
            if ( layersAreOptional ) {
                continue;
            }

            std::cerr << "AppearanceFactory::createCatalog [MISSING LAYER] '" << field << "' option '" << option.id() << "' needs the layer '" << layer << "'" << std::endl;
            return false;
        }

        const std::string idImage = "appearance-" + field + "-" + option.id() + "-" + layer;

        if ( !imageManager.loadImage( idImage, appearancePath + layersJson[ layer ].asString() ) ) {
            std::cerr << "AppearanceFactory::createCatalog [MISSING ART] '" << field << "' option '" << option.id() << "' layer '" << layer << "'" << std::endl;
            return false;
        }

        option.setLayer( layer, idImage );
    }

    return true;
}

void AppearanceFactory::loadSalonFields( const Json::Value& catalogJson, Domain::AppearanceCatalog& catalog ) {
    const Json::Value& salonFieldsJson = catalogJson[ "salonFields" ];

    if ( !salonFieldsJson.isArray() || salonFieldsJson.empty() ) {
        std::cerr << "AppearanceFactory::createCatalog [NO SALON FIELDS] the salon has nothing to edit" << std::endl;
        return;
    }

    const std::vector<std::string>& fields = Domain::AppearanceCatalog::fields();

    for ( const auto& fieldJson : salonFieldsJson ) {
        const std::string field = fieldJson.asString();

        if ( std::find( fields.begin(), fields.end(), field ) == fields.end() ) {
            std::cerr << "AppearanceFactory::createCatalog [UNKNOWN SALON FIELD] '" << field << "' is not an appearance field" << std::endl;
            continue;
        }

        if ( catalog.isSalonField( field ) ) {
            continue;
        }

        catalog.addSalonField( field );
    }
}

bool AppearanceFactory::isHexColor( const std::string& color ) {
    if ( color.size() != 7 || color.front() != '#' ) {
        return false;
    }

    for ( size_t index = 1; index < color.size(); ++index ) {
        if ( !std::isxdigit( static_cast<unsigned char>( color[ index ] ) ) ) {
            return false;
        }
    }

    return true;
}

} // namespace Manager
