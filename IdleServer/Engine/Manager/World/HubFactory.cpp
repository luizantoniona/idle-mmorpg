#include "HubFactory.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>

#include <Domain/Action/ActionHelper.h>
#include <Domain/World/ActivityHotspot.h>
#include <Domain/World/HotspotHelper.h>
#include <Domain/World/MerchantHotspot.h>
#include <Domain/World/SalonHotspot.h>
#include <Domain/World/ScreenHotspot.h>
#include <Engine/Manager/Action/ActionFactory.h>
#include <Engine/Manager/Item/ItemManager.h>
#include <Engine/Manager/Server/ServerConfigurationManager.h>
#include <Engine/Manager/Server/ServerImageManager.h>
#include <Shared/Commons/Singleton.h>
#include <Shared/Helper/JsonHelper.h>

#include "StageFactory.h"

namespace Manager {

namespace {

constexpr int SCENE_WIDTH = 1280;
constexpr int SCENE_HEIGHT = 900;
constexpr double MIN_ART_SCALE = 0.25;
constexpr double MAX_ART_SCALE = 4.0;
constexpr double MAX_LAYER_PARALLAX = 1.0;
constexpr std::size_t MAX_SCENE_LAYERS = 8;
constexpr std::size_t BACKGROUND_BUDGET_BYTES = 60 * 1024;
constexpr std::size_t BUILDING_BUDGET_BYTES = 8 * 1024;
constexpr std::size_t HUB_BUDGET_BYTES = 120 * 1024;

const char* const HUB_ART_FOLDER = "art";
const char* const SHARED_BUILDING_FOLDER = "buildings";
const char* const BACKGROUND_TYPE = "bg";
const char* const BUILDING_TYPE = "bld";
const char* const ART_EXTENSION = ".svg";

const std::vector<std::string> FORBIDDEN_ART_CONTENT = { "<script", "<foreignobject", "data:", "href=\"http", "href='http" };
const std::vector<std::string> DISCOURAGED_ART_CONTENT = { "<text", "<image" };

bool contains( const std::string& text, const std::string& part ) {
    return text.find( part ) != std::string::npos;
}

bool isArtName( const std::string& name ) {
    return !name.empty() && std::all_of( name.begin(), name.end(), []( unsigned char character ) {
        return std::islower( character ) || std::isdigit( character ) || character == '_';
    } );
}

} // namespace

std::unique_ptr<Domain::Hub> HubFactory::createHub( const std::string& worldPath, const std::string& idHub, int mapWidth, int mapHeight ) {
    const std::string hubPath = worldPath + "hubs/" + idHub + "/";

    std::cout << "HubFactory::createHub Creating Hub: " << hubPath << std::endl;

    Json::Value hubJson = Helper::JsonHelper::loadJsonFile( hubPath + "hub.json" );

    if ( hubJson[ "id" ].asString() != idHub ) {
        std::cerr << "HubFactory::createHub [ID MISMATCH] folder " << idHub << " declares id '" << hubJson[ "id" ].asString() << "'" << std::endl;
        return nullptr;
    }

    if ( !hubJson[ "stages" ].isArray() || hubJson[ "stages" ].empty() ) {
        std::cerr << "HubFactory::createHub [NO STAGES] " << idHub << std::endl;
        return nullptr;
    }

    auto hub = std::make_unique<Domain::Hub>();
    hub->setId( idHub );
    hub->setName( hubJson[ "name" ].asString() );
    hub->setDescription( hubJson[ "description" ].asString() );

    const Json::Value& unlockJson = hubJson[ "unlock" ];

    if ( unlockJson.isObject() ) {
        hub->setHasUnlock( true );
        hub->setUnlockMinLevel( unlockJson.get( "minLevel", 1 ).asInt() );

        if ( hub->unlockMinLevel() < 1 ) {
            std::cerr << "HubFactory::createHub [INVALID UNLOCK LEVEL] " << idHub << std::endl;
            return nullptr;
        }

        for ( const Json::Value& costJson : unlockJson[ "cost" ] ) {
            const Domain::HubCost cost = Domain::HubCost::fromJson( costJson );

            if ( !cost.isValid() ) {
                std::cerr << "HubFactory::createHub [INVALID UNLOCK COST] " << costJson.toStyledString() << " in hub " << idHub << " (type is ITEM with an id, or a currency type, plus an amount above 0)" << std::endl;
                return nullptr;
            }

            if ( cost.isCurrency() && !Commons::Singleton<Manager::ServerConfigurationManager>::instance().economy().currencyByType( cost.currency() ) ) {
                std::cerr << "HubFactory::createHub [UNKNOWN UNLOCK COST CURRENCY] " << costJson[ "type" ].asString() << " in hub " << idHub << std::endl;

            } else if ( !cost.isCurrency() && !Commons::Singleton<Manager::ItemManager>::instance().itemById( cost.id() ) ) {
                std::cerr << "HubFactory::createHub [UNKNOWN UNLOCK COST ITEM] " << cost.id() << " in hub " << idHub << std::endl;
            }

            hub->addUnlockCost( cost );
        }

        for ( const Json::Value& requirementJson : unlockJson[ "requires" ] ) {
            Domain::HubRequirement requirement;
            requirement.setIdHub( requirementJson[ "hub" ].asString() );
            requirement.setStage( requirementJson[ "stage" ].asInt() );

            if ( requirement.idHub().empty() || requirement.idHub() == idHub || requirement.stage() < 1 ) {
                std::cerr << "HubFactory::createHub [INVALID UNLOCK REQUIREMENT] hub '" << requirement.idHub() << "' stage " << requirement.stage() << " in hub " << idHub << std::endl;
                return nullptr;
            }

            hub->addUnlockRequirement( requirement );
        }
    }

    createMapPosition( hubJson[ "map" ], mapWidth, mapHeight, *hub );

    hub->setActions( ActionFactory::createHubActions( hubJson[ "actions" ], hubPath + "hub.json" ) );

    createScene( worldPath, hubJson[ "scene" ], *hub );

    for ( const Json::Value& stageEntry : hubJson[ "stages" ] ) {
        const std::string stageFile = hubPath + stageEntry.asString() + ".json";

        auto stage = StageFactory::createStage( stageFile );

        if ( !stage ) {
            std::cerr << "HubFactory::createHub failed to load stage: " << stageFile << std::endl;
            continue;
        }

        hub->addStage( std::move( stage ) );
    }

    for ( int level = 1; level <= static_cast<int>( hub->stages().size() ); ++level ) {
        if ( !hub->stageByLevel( level ) ) {
            std::cerr << "HubFactory::createHub [MISSING STAGE LEVEL] " << level << " in hub " << idHub << " (levels must be sequential from 1 and unique)" << std::endl;
        }
    }

    std::cout << "HubFactory::createHub Number of stages loaded: " << hub->stages().size() << std::endl;

    return hub;
}

void HubFactory::createMapPosition( const Json::Value& mapJson, int mapWidth, int mapHeight, Domain::Hub& hub ) {
    const bool valid = mapJson.isObject() && mapJson[ "x" ].isInt() && mapJson[ "y" ].isInt() && mapJson[ "x" ].asInt() >= 0 && mapJson[ "x" ].asInt() <= mapWidth && mapJson[ "y" ].asInt() >= 0 && mapJson[ "y" ].asInt() <= mapHeight;

    if ( !valid ) {
        std::cerr << "HubFactory::createMapPosition [INVALID OR MISSING MAP POSITION] hub " << hub.id() << " (needs integer x in 0.." << mapWidth << " and y in 0.." << mapHeight << "); using the center" << std::endl;
        return;
    }

    hub.setMapPosition( mapJson[ "x" ].asInt(), mapJson[ "y" ].asInt() );
}

void HubFactory::createScene( const std::string& worldPath, const Json::Value& sceneJson, Domain::Hub& hub ) {
    std::size_t hubArtBytes = 0;

    if ( sceneJson.isMember( "background" ) ) {
        std::cerr << "HubFactory::createScene [OBSOLETE BACKGROUND] hub " << hub.id() << " (use scene.layers, a list of { file, parallax, front })" << std::endl;
    }

    hub.setSceneLayers( createSceneLayers( worldPath, sceneJson[ "layers" ], hub, hubArtBytes ) );

    if ( sceneJson.isMember( "hero" ) ) {
        const Json::Value& heroJson = sceneJson[ "hero" ];
        const bool valid = heroJson.isObject() && heroJson[ "x" ].isInt() && heroJson[ "y" ].isInt() && heroJson[ "x" ].asInt() >= 0 && heroJson[ "x" ].asInt() <= SCENE_WIDTH && heroJson[ "y" ].asInt() >= 0 && heroJson[ "y" ].asInt() <= SCENE_HEIGHT;

        if ( valid ) {
            hub.setHero( heroJson[ "x" ].asInt(), heroJson[ "y" ].asInt() );
        } else {
            std::cerr << "HubFactory::createScene [INVALID HERO] hub " << hub.id() << " (needs integer x in 0.." << SCENE_WIDTH << " and y in 0.." << SCENE_HEIGHT << ")" << std::endl;
        }
    }

    hub.setHotspots( createHotspots( worldPath, sceneJson, hub, hubArtBytes ) );

    if ( hubArtBytes > HUB_BUDGET_BYTES ) {
        std::cerr << "HubFactory::createScene [HUB ART TOO BIG] hub " << hub.id() << " uses " << hubArtBytes << " bytes (budget " << HUB_BUDGET_BYTES << ")" << std::endl;
    }
}

std::vector<Domain::HubSceneLayer> HubFactory::createSceneLayers( const std::string& worldPath, const Json::Value& layersJson, const Domain::Hub& hub, std::size_t& hubArtBytes ) {
    std::vector<Domain::HubSceneLayer> layers;

    if ( layersJson.isNull() ) {
        return layers;
    }

    if ( !layersJson.isArray() || layersJson.size() > MAX_SCENE_LAYERS ) {
        std::cerr << "HubFactory::createSceneLayers [INVALID LAYERS] hub " << hub.id() << " (must be a list of at most " << MAX_SCENE_LAYERS << " entries)" << std::endl;
        return layers;
    }

    for ( const Json::Value& layerJson : layersJson ) {
        const bool validFile = layerJson.isObject() && layerJson[ "file" ].isString();
        const bool validParallax = !layerJson.isMember( "parallax" ) || layerJson[ "parallax" ].isNumeric();
        const bool validFront = !layerJson.isMember( "front" ) || layerJson[ "front" ].isBool();

        if ( !validFile || !validParallax || !validFront ) {
            std::cerr << "HubFactory::createSceneLayers [INVALID LAYER] hub " << hub.id() << " (needs a file string, an optional numeric parallax and an optional boolean front)" << std::endl;
            continue;
        }

        const double parallax = layerJson.get( "parallax", 0.0 ).asDouble();

        if ( parallax < -MAX_LAYER_PARALLAX || parallax > MAX_LAYER_PARALLAX ) {
            std::cerr << "HubFactory::createSceneLayers [PARALLAX OUT OF RANGE] " << parallax << " in hub " << hub.id() << " (allowed -" << MAX_LAYER_PARALLAX << ".." << MAX_LAYER_PARALLAX << ")" << std::endl;
            continue;
        }

        const std::string image = loadArt( worldPath, hub, true, layerJson[ "file" ].asString(), hubArtBytes );

        if ( image.empty() ) {
            continue;
        }

        layers.push_back( Domain::HubSceneLayer( image, parallax, layerJson.get( "front", false ).asBool() ) );
    }

    return layers;
}

std::string HubFactory::loadArt( const std::string& worldPath, const Domain::Hub& hub, bool background, const std::string& artPath, std::size_t& hubArtBytes ) {
    const std::string hubPrefix = std::string( HUB_ART_FOLDER ) + "/";
    const std::string sharedPrefix = std::string( SHARED_BUILDING_FOLDER ) + "/";
    const std::string extension = ART_EXTENSION;

    const bool inHubFolder = artPath.compare( 0, hubPrefix.size(), hubPrefix ) == 0;
    const bool inSharedFolder = !background && artPath.compare( 0, sharedPrefix.size(), sharedPrefix ) == 0;
    const bool isSvg = artPath.size() > extension.size() && artPath.compare( artPath.size() - extension.size(), extension.size(), extension ) == 0;

    if ( ( !inHubFolder && !inSharedFolder ) || !isSvg ) {
        std::cerr << "HubFactory::loadArt [NOT AN SVG IN AN ART FOLDER] '" << artPath << "' in hub " << hub.id() << " (expected " << hubPrefix << "<name>" << extension << ( background ? "" : " or " + sharedPrefix + "<name>" + extension ) << ")" << std::endl;
        return "";
    }

    const std::string prefix = inHubFolder ? hubPrefix : sharedPrefix;
    const std::string name = artPath.substr( prefix.size(), artPath.size() - prefix.size() - extension.size() );

    if ( !isArtName( name ) ) {
        std::cerr << "HubFactory::loadArt [INVALID ART NAME] '" << name << "' in hub " << hub.id() << " (only a-z, 0-9 and _)" << std::endl;
        return "";
    }

    const std::string filePath = inHubFolder ? worldPath + "hubs/" + hub.id() + "/" + artPath : worldPath + artPath;
    std::ifstream file( filePath, std::ios::binary );

    if ( !file.is_open() ) {
        std::cerr << "HubFactory::loadArt [ART NOT FOUND] " << filePath << " in hub " << hub.id() << std::endl;
        return "";
    }

    std::string content( ( std::istreambuf_iterator<char>( file ) ), std::istreambuf_iterator<char>() );
    std::string lowered = content;
    std::transform( lowered.begin(), lowered.end(), lowered.begin(), []( unsigned char character ) { return static_cast<char>( std::tolower( character ) ); } );

    for ( const auto& forbidden : FORBIDDEN_ART_CONTENT ) {
        if ( contains( lowered, forbidden ) ) {
            std::cerr << "HubFactory::loadArt [FORBIDDEN CONTENT] '" << forbidden << "' in " << filePath << std::endl;
            return "";
        }
    }

    for ( const auto& discouraged : DISCOURAGED_ART_CONTENT ) {
        if ( contains( lowered, discouraged ) ) {
            std::cerr << "HubFactory::loadArt [DISCOURAGED CONTENT] '" << discouraged << "' in " << filePath << std::endl;
        }
    }

    const std::size_t rootStart = lowered.find( "<svg" );
    const std::string root = rootStart == std::string::npos ? "" : lowered.substr( rootStart, lowered.find( '>', rootStart ) - rootStart );

    if ( !contains( root, "width=" ) || !contains( root, "height=" ) || !contains( root, "viewbox=" ) ) {
        std::cerr << "HubFactory::loadArt [SVG ROOT WITHOUT SIZE] " << filePath << " (needs width, height and viewBox)" << std::endl;
    }

    const std::size_t budget = background ? BACKGROUND_BUDGET_BYTES : BUILDING_BUDGET_BYTES;

    if ( content.size() > budget ) {
        std::cerr << "HubFactory::loadArt [SVG TOO BIG] " << filePath << " has " << content.size() << " bytes (budget " << budget << ")" << std::endl;
    }

    const std::string imageId = ( background ? BACKGROUND_TYPE : BUILDING_TYPE ) + std::string( inHubFolder ? "-" + hub.id() + "-" : "-" ) + name;

    if ( !Commons::Singleton<Manager::ServerImageManager>::instance().loadImage( imageId, filePath ) ) {
        return "";
    }

    hubArtBytes += content.size();

    return imageId;
}

std::vector<std::string> HubFactory::createStock( const Json::Value& stockJson, const Domain::MerchantHotspot& hotspot, const Domain::Hub& hub ) {
    std::vector<std::string> stock;
    const auto& itemManager = Commons::Singleton<Manager::ItemManager>::instance();

    for ( const Json::Value& idJson : stockJson ) {
        const std::string idItem = idJson.asString();
        const Domain::Item* item = itemManager.itemById( idItem );

        if ( !item || item->price() <= 0 ) {
            std::cerr << "HubFactory::createStock [INVALID STOCK ITEM] '" << idItem << "' in merchant " << hotspot.id() << " of hub " << hub.id() << " (needs an existing item with a price above 0)" << std::endl;
            continue;
        }

        if ( std::find( stock.begin(), stock.end(), idItem ) != stock.end() ) {
            std::cerr << "HubFactory::createStock [DUPLICATE STOCK ITEM] '" << idItem << "' in merchant " << hotspot.id() << " of hub " << hub.id() << std::endl;
            continue;
        }

        stock.push_back( idItem );
    }

    if ( stock.empty() ) {
        std::cerr << "HubFactory::createStock [EMPTY STOCK] merchant " << hotspot.id() << " of hub " << hub.id() << " sells nothing" << std::endl;
    }

    return stock;
}

std::unique_ptr<Domain::HubHotspot> HubFactory::createHotspot( Domain::HotspotType type ) {
    switch ( type ) {
    case Domain::HotspotType::TRAIN:
    case Domain::HotspotType::MINING:
    case Domain::HotspotType::WOODCUTTING:
    case Domain::HotspotType::FISHING:
    case Domain::HotspotType::HERBALISM:
        return std::make_unique<Domain::ActivityHotspot>( type );
    case Domain::HotspotType::COMBAT:
    case Domain::HotspotType::MAP:
    case Domain::HotspotType::HERO:
    case Domain::HotspotType::BAG:
        return std::make_unique<Domain::ScreenHotspot>( type );
    case Domain::HotspotType::SALON:
        return std::make_unique<Domain::SalonHotspot>();
    case Domain::HotspotType::MERCHANT:
        return std::make_unique<Domain::MerchantHotspot>();
    default:
        return nullptr;
    }
}

void HubFactory::createHotspotArt( const std::string& worldPath, const Json::Value& hotspotJson, const Domain::Hub& hub, Domain::HubHotspot& hotspot, std::size_t& hubArtBytes ) {
    const bool insideScene = hotspot.x() >= 0 && hotspot.x() <= SCENE_WIDTH && hotspot.y() >= 0 && hotspot.y() <= SCENE_HEIGHT;
    const Json::Value& scaleJson = hotspotJson.get( "scale", 1.0 );
    const bool validScale = scaleJson.isNumeric() && scaleJson.asDouble() >= MIN_ART_SCALE && scaleJson.asDouble() <= MAX_ART_SCALE;

    if ( !hotspotJson[ "art" ].isString() ) {
        std::cerr << "HubFactory::createHotspotArt [INVALID ART] hotspot " << hotspot.id() << " of hub " << hub.id() << " (must be a path string)" << std::endl;
    } else if ( !insideScene ) {
        std::cerr << "HubFactory::createHotspotArt [ART OUT OF SCENE] hotspot " << hotspot.id() << " of hub " << hub.id() << " (x in 0.." << SCENE_WIDTH << ", y in 0.." << SCENE_HEIGHT << ")" << std::endl;
    } else if ( !validScale ) {
        std::cerr << "HubFactory::createHotspotArt [INVALID SCALE] hotspot " << hotspot.id() << " of hub " << hub.id() << " (must be " << MIN_ART_SCALE << ".." << MAX_ART_SCALE << ")" << std::endl;
    } else {
        hotspot.setArt( loadArt( worldPath, hub, false, hotspotJson[ "art" ].asString(), hubArtBytes ) );
        hotspot.setScale( scaleJson.asDouble() );
    }
}

void HubFactory::createHotspotScreenArt( const std::string& worldPath, const Json::Value& hotspotJson, const Domain::Hub& hub, Domain::HubHotspot& hotspot, std::size_t& hubArtBytes ) {
    if ( !hotspotJson[ "screenArt" ].isString() ) {
        std::cerr << "HubFactory::createHotspotScreenArt [INVALID SCREEN ART] hotspot " << hotspot.id() << " of hub " << hub.id() << " (must be a path string)" << std::endl;
        return;
    }

    hotspot.setScreenArt( loadArt( worldPath, hub, true, hotspotJson[ "screenArt" ].asString(), hubArtBytes ) );
}

void HubFactory::checkHotspotAction( const Domain::HubHotspot& hotspot, const Domain::Hub& hub ) {
    if ( hotspot.actionType() == Domain::ActionType::UNKNOWN ) {
        return;
    }

    for ( const auto& action : hub.actions() ) {
        if ( action.type() == hotspot.actionType() ) {
            return;
        }
    }

    std::cerr << "HubFactory::checkHotspotAction [ACTION NOT IN HUB] " << Domain::HotspotHelper::typeToString( hotspot.type() ) << " in hotspot " << hotspot.id() << " of hub " << hub.id() << std::endl;
}

std::vector<std::unique_ptr<Domain::HubHotspot>> HubFactory::createHotspots( const std::string& worldPath, const Json::Value& sceneJson, const Domain::Hub& hub, std::size_t& hubArtBytes ) {
    std::vector<std::unique_ptr<Domain::HubHotspot>> hotspots;
    bool hasCombatHotspot = false;

    for ( const Json::Value& hotspotJson : sceneJson[ "hotspots" ] ) {
        const std::string idHotspot = hotspotJson[ "id" ].asString();
        const Domain::HotspotType hotspotType = Domain::HotspotHelper::stringToType( hotspotJson[ "type" ].asString() );
        std::unique_ptr<Domain::HubHotspot> hotspot = idHotspot.empty() ? nullptr : createHotspot( hotspotType );

        if ( !hotspot ) {
            std::cerr << "HubFactory::createHotspots [INVALID HOTSPOT] '" << idHotspot << "' in hub " << hub.id() << " (needs an id and a known type, got '" << hotspotJson[ "type" ].asString() << "')" << std::endl;
            continue;
        }

        hotspot->setId( idHotspot );
        hotspot->setLabel( hotspotJson[ "label" ].asString() );
        hotspot->setCaption( hotspotJson[ "caption" ].asString() );
        hotspot->setTone( hotspotJson.get( "tone", "action" ).asString() );
        hotspot->setX( hotspotJson[ "x" ].asInt() );
        hotspot->setY( hotspotJson[ "y" ].asInt() );

        if ( hotspot->tone() != "action" && hotspot->tone() != "danger" ) {
            std::cerr << "HubFactory::createHotspots [UNKNOWN TONE] " << hotspot->tone() << " in hotspot " << hotspot->id() << " of hub " << hub.id() << std::endl;
            continue;
        }

        const bool duplicated = std::any_of( hotspots.begin(), hotspots.end(), [ & ]( const auto& existing ) {
            return existing->id() == idHotspot;
        } );

        if ( duplicated ) {
            std::cerr << "HubFactory::createHotspots [DUPLICATE HOTSPOT] " << idHotspot << " in hub " << hub.id() << std::endl;
            continue;
        }

        hasCombatHotspot = hasCombatHotspot || hotspotType == Domain::HotspotType::COMBAT;

        checkHotspotAction( *hotspot, hub );

        if ( hotspotJson.isMember( "art" ) ) {
            createHotspotArt( worldPath, hotspotJson, hub, *hotspot, hubArtBytes );
        }

        if ( hotspotJson.isMember( "screenArt" ) ) {
            createHotspotScreenArt( worldPath, hotspotJson, hub, *hotspot, hubArtBytes );
        }

        if ( auto* merchant = dynamic_cast<Domain::MerchantHotspot*>( hotspot.get() ) ) {
            merchant->setStock( createStock( hotspotJson[ "stock" ], *merchant, hub ) );
        }

        hotspots.push_back( std::move( hotspot ) );
    }

    if ( !hasCombatHotspot ) {
        std::cerr << "HubFactory::createHotspots [NO COMBAT HOTSPOT] hub " << hub.id() << " has no way to open the combat screen" << std::endl;
    }

    return hotspots;
}

} // namespace Manager
