#include "HubFactory.h"

#include <iostream>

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

} // namespace Manager
