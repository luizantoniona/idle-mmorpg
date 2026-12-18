#include "AppearanceFactory.h"

#include <cctype>
#include <iostream>
#include <set>

#include <Shared/Helper/JsonHelper.h>

namespace Manager {

namespace {
const std::set<std::string> COLOR_FIELDS = { Domain::AppearanceCatalog::FIELD_SKIN_TONE, Domain::AppearanceCatalog::FIELD_HAIR_COLOR };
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

            catalog.addOption( field, option );
        }
    }

    return catalog;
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
