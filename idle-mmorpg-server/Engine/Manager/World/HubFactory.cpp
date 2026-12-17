#include "HubFactory.h"

#include <iostream>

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
