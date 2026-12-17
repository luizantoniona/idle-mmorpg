#include "HubFactory.h"

#include <iostream>

#include <Domain/Action/ActionHelper.h>
#include <Domain/Item/ItemHelper.h>
#include <Engine/Manager/Action/ActionFactory.h>
#include <Engine/Manager/Item/ItemManager.h>
#include <Shared/Commons/Singleton.h>
#include <Shared/Helper/JsonHelper.h>

#include "StageFactory.h"

namespace Manager {

std::unique_ptr<Domain::Hub> HubFactory::createHub( const std::string& worldPath, const std::string& idHub ) {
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
        hub->setUnlockMinLevel( unlockJson[ "minLevel" ].asInt() );

        if ( hub->unlockMinLevel() < 1 ) {
            std::cerr << "HubFactory::createHub [INVALID UNLOCK LEVEL] " << idHub << std::endl;
            return nullptr;
        }

        for ( const Json::Value& costJson : unlockJson[ "cost" ] ) {
            Domain::HubCost cost;
            cost.setId( costJson[ "id" ].asString() );
            cost.setAmount( costJson[ "amount" ].asInt() );

            if ( costJson[ "type" ].asString() != "ITEM" || cost.amount() <= 0 ) {
                std::cerr << "HubFactory::createHub [INVALID UNLOCK COST] " << cost.id() << " in hub " << idHub << std::endl;
                return nullptr;
            }

            if ( !Domain::ItemHelper::isCurrencyId( cost.id() ) && !Commons::Singleton<Manager::ItemManager>::instance().itemById( cost.id() ) ) {
                std::cerr << "HubFactory::createHub [UNKNOWN UNLOCK COST ITEM] " << cost.id() << " in hub " << idHub << std::endl;
            }

            hub->addUnlockCost( cost );
        }
    }

    hub->setActions( ActionFactory::createHubActions( hubJson[ "actions" ], hubPath + "hub.json" ) );

    hub->setHotspots( createHotspots( hubJson[ "scene" ], *hub ) );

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

std::vector<Domain::HubHotspot> HubFactory::createHotspots( const Json::Value& sceneJson, const Domain::Hub& hub ) {
    std::vector<Domain::HubHotspot> hotspots;
    bool hasCombatHotspot = false;

    for ( const Json::Value& hotspotJson : sceneJson[ "hotspots" ] ) {
        Domain::HubHotspot hotspot;
        hotspot.setId( hotspotJson[ "id" ].asString() );
        hotspot.setLabel( hotspotJson[ "label" ].asString() );
        hotspot.setCaption( hotspotJson[ "caption" ].asString() );
        hotspot.setTone( hotspotJson.get( "tone", "action" ).asString() );
        hotspot.setX( hotspotJson[ "x" ].asInt() );
        hotspot.setY( hotspotJson[ "y" ].asInt() );

        const bool hasAction = hotspotJson.isMember( "action" );
        const bool hasScreen = hotspotJson.isMember( "screen" );

        if ( hotspot.id().empty() || hasAction == hasScreen ) {
            std::cerr << "HubFactory::createHotspots [INVALID HOTSPOT] '" << hotspot.id() << "' in hub " << hub.id() << " (needs an id and exactly one of action or screen)" << std::endl;
            continue;
        }

        if ( hotspot.tone() != "action" && hotspot.tone() != "danger" ) {
            std::cerr << "HubFactory::createHotspots [UNKNOWN TONE] " << hotspot.tone() << " in hotspot " << hotspot.id() << " of hub " << hub.id() << std::endl;
            continue;
        }

        bool duplicated = false;

        for ( const auto& existing : hotspots ) {
            duplicated = duplicated || existing.id() == hotspot.id();
        }

        if ( duplicated ) {
            std::cerr << "HubFactory::createHotspots [DUPLICATE HOTSPOT] " << hotspot.id() << " in hub " << hub.id() << std::endl;
            continue;
        }

        if ( hasScreen ) {
            const std::string screen = hotspotJson[ "screen" ].asString();

            if ( screen != "hero" && screen != "bag" && screen != "map" && screen != "combat" ) {
                std::cerr << "HubFactory::createHotspots [UNKNOWN SCREEN] " << screen << " in hotspot " << hotspot.id() << " of hub " << hub.id() << std::endl;
                continue;
            }

            hotspot.setScreen( screen );
            hasCombatHotspot = hasCombatHotspot || screen == "combat";

        } else {
            const Domain::ActionType actionType = Domain::ActionHelper::stringToType( hotspotJson[ "action" ].asString() );

            if ( actionType == Domain::ActionType::UNKNOWN ) {
                std::cerr << "HubFactory::createHotspots [UNKNOWN ACTION] " << hotspotJson[ "action" ].asString() << " in hotspot " << hotspot.id() << " of hub " << hub.id() << std::endl;
                continue;
            }

            bool inHub = false;

            for ( const auto& action : hub.actions() ) {
                inHub = inHub || action.type() == actionType;
            }

            if ( !inHub ) {
                std::cerr << "HubFactory::createHotspots [ACTION NOT IN HUB] " << hotspotJson[ "action" ].asString() << " in hotspot " << hotspot.id() << " of hub " << hub.id() << std::endl;
            }

            hotspot.setActionType( actionType );
        }

        hotspots.push_back( hotspot );
    }

    if ( !hasCombatHotspot ) {
        std::cerr << "HubFactory::createHotspots [NO COMBAT HOTSPOT] hub " << hub.id() << " has no way to open the combat screen" << std::endl;
    }

    return hotspots;
}

} // namespace Manager
