#include "WorldFactory.h"

#include <iostream>

#include <Shared/Helper/JsonHelper.h>

#include "HubFactory.h"

namespace Manager {

std::unique_ptr<Domain::World> WorldFactory::createWorld( const std::string& mapPath ) {
    std::cout << "WorldFactory::createWorld" << std::endl;

    std::unique_ptr<Domain::World> world = std::make_unique<Domain::World>();

    Json::Value worldJson = Helper::JsonHelper::loadJsonFile( mapPath + "world.json" );

    if ( !worldJson.isMember( "hubs" ) || !worldJson[ "hubs" ].isArray() ) {
        std::cerr << "WorldFactory::createWorld missing or invalid 'hubs' array in world.json" << std::endl;
        return nullptr;
    }

    for ( const Json::Value& hubEntry : worldJson[ "hubs" ] ) {
        const std::string idHub = hubEntry.asString();

        if ( world->hubById( idHub ) ) {
            std::cerr << "WorldFactory::createWorld [DUPLICATED HUB] " << idHub << std::endl;
            continue;
        }

        auto hub = HubFactory::createHub( mapPath, idHub );

        if ( !hub ) {
            std::cerr << "WorldFactory::createWorld failed to load hub: " << idHub << std::endl;
            continue;
        }

        world->addHub( std::move( hub ) );
    }

    if ( world->hubs().empty() ) {
        std::cerr << "WorldFactory::createWorld no hub could be loaded" << std::endl;
        return nullptr;
    }

    std::cout << "WorldFactory::createWorld Number of hubs loaded: " << world->hubs().size() << std::endl;

    return world;
}

} // namespace Manager
