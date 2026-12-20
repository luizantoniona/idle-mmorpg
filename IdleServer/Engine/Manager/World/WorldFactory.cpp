#include "WorldFactory.h"

#include <iostream>
#include <set>
#include <string>
#include <vector>

#include <Engine/Manager/Server/ServerConfigurationManager.h>
#include <Shared/Commons/Singleton.h>
#include <Shared/Helper/JsonHelper.h>

#include "HubFactory.h"

namespace Manager {

namespace {

constexpr int MIN_MAP_SIZE = 100;
constexpr int MAX_MAP_SIZE = 10000;
constexpr int FALLBACK_MAP_SIZE = 1000;

} // namespace

std::unique_ptr<Domain::World> WorldFactory::createWorld( const std::string& mapPath ) {
    std::cout << "WorldFactory::createWorld" << std::endl;

    std::unique_ptr<Domain::World> world = std::make_unique<Domain::World>();

    Json::Value worldJson = Helper::JsonHelper::loadJsonFile( mapPath + "world.json" );

    if ( !worldJson.isMember( "hubs" ) || !worldJson[ "hubs" ].isArray() ) {
        std::cerr << "WorldFactory::createWorld missing or invalid 'hubs' array in world.json" << std::endl;
        return nullptr;
    }

    const Json::Value& mapJson = worldJson[ "map" ];
    const bool validMap = mapJson.isObject() && mapJson[ "width" ].isInt() && mapJson[ "height" ].isInt() && mapJson[ "width" ].asInt() >= MIN_MAP_SIZE && mapJson[ "width" ].asInt() <= MAX_MAP_SIZE && mapJson[ "height" ].asInt() >= MIN_MAP_SIZE && mapJson[ "height" ].asInt() <= MAX_MAP_SIZE;

    if ( !validMap ) {
        std::cerr << "WorldFactory::createWorld [INVALID OR MISSING MAP SIZE] world.json needs map.width and map.height as integers in " << MIN_MAP_SIZE << ".." << MAX_MAP_SIZE << "; using " << FALLBACK_MAP_SIZE << " x " << FALLBACK_MAP_SIZE << std::endl;
    }

    world->setMapSize( validMap ? mapJson[ "width" ].asInt() : FALLBACK_MAP_SIZE, validMap ? mapJson[ "height" ].asInt() : FALLBACK_MAP_SIZE );

    for ( const Json::Value& hubEntry : worldJson[ "hubs" ] ) {
        const std::string idHub = hubEntry.asString();

        if ( world->hubById( idHub ) ) {
            std::cerr << "WorldFactory::createWorld [DUPLICATED HUB] " << idHub << std::endl;
            continue;
        }

        auto hub = HubFactory::createHub( mapPath, idHub, world->mapWidth(), world->mapHeight() );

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

    const std::string& configuredHub = Commons::Singleton<Manager::ServerConfigurationManager>::instance().characters().startHub();

    if ( world->hubById( configuredHub ) ) {
        world->setStartingHub( configuredHub );

    } else {
        std::cerr << "WorldFactory::createWorld [UNKNOWN STARTING HUB] '" << configuredHub << "' (characters.start.hub in configuration.json); using '" << world->startingHub()->id() << "'" << std::endl;
    }

    for ( const auto& hub : world->hubs() ) {
        for ( const auto& requirement : hub->unlockRequirements() ) {
            Domain::Hub* required = world->hubById( requirement.idHub() );

            if ( !required || !required->hasStageByLevel( requirement.stage() ) ) {
                std::cerr << "WorldFactory::createWorld [UNKNOWN UNLOCK REQUIREMENT] hub " << hub->id() << " requires stage " << requirement.stage() << " of '" << requirement.idHub() << "', which does not exist" << std::endl;
            }
        }
    }

    if ( world->hubs().size() > 1 ) {
        Json::Value routesJson = Helper::JsonHelper::loadJsonFile( mapPath + "routes.json" );

        for ( const Json::Value& routeJson : routesJson[ "routes" ] ) {
            const std::string idHubA = routeJson[ "from" ].asString();
            const std::string idHubB = routeJson[ "to" ].asString();

            if ( !world->hubById( idHubA ) || !world->hubById( idHubB ) || idHubA == idHubB ) {
                std::cerr << "WorldFactory::createWorld [INVALID ROUTE] " << idHubA << " -> " << idHubB << std::endl;
                continue;
            }

            world->addRoute( idHubA, idHubB );
        }

        std::set<std::string> reachable;
        std::vector<std::string> pending;
        pending.push_back( world->startingHub()->id() );

        while ( !pending.empty() ) {
            const std::string idHub = pending.back();
            pending.pop_back();

            if ( !reachable.insert( idHub ).second ) {
                continue;
            }

            for ( const std::string& neighborId : world->neighbors( idHub ) ) {
                pending.push_back( neighborId );
            }
        }

        for ( const auto& hub : world->hubs() ) {
            if ( reachable.find( hub->id() ) == reachable.end() ) {
                std::cerr << "WorldFactory::createWorld [UNREACHABLE HUB] " << hub->id() << " has no route from the starting hub" << std::endl;
            }
        }
    }

    std::cout << "WorldFactory::createWorld Number of hubs loaded: " << world->hubs().size() << std::endl;

    return world;
}

} // namespace Manager
