#include "World.h"

namespace Domain {

World::World() :
    _hubs(),
    _routes(),
    _startingHub( "" ) {
}

std::vector<std::unique_ptr<Hub>>& World::hubs() {
    return _hubs;
}

const std::vector<std::unique_ptr<Hub>>& World::hubs() const {
    return _hubs;
}

void World::addHub( std::unique_ptr<Hub> hub ) {
    _hubs.push_back( std::move( hub ) );
}

Hub* World::hubById( const std::string& idHub ) {
    for ( const auto& hub : _hubs ) {
        if ( hub->id() == idHub ) {
            return hub.get();
        }
    }
    return nullptr;
}

Hub* World::startingHub() {
    Hub* configured = hubById( _startingHub );

    if ( configured ) {
        return configured;
    }

    return _hubs.empty() ? nullptr : _hubs.front().get();
}

void World::setStartingHub( const std::string& idHub ) {
    _startingHub = idHub;
}

void World::addRoute( const std::string& idHubA, const std::string& idHubB ) {
    _routes.push_back( std::make_pair( idHubA, idHubB ) );
}

bool World::connected( const std::string& idHubA, const std::string& idHubB ) const {
    for ( const auto& route : _routes ) {
        if ( ( route.first == idHubA && route.second == idHubB ) || ( route.first == idHubB && route.second == idHubA ) ) {
            return true;
        }
    }
    return false;
}

std::vector<std::string> World::neighbors( const std::string& idHub ) const {
    std::vector<std::string> neighborIds;

    for ( const auto& route : _routes ) {
        if ( route.first == idHub ) {
            neighborIds.push_back( route.second );

        } else if ( route.second == idHub ) {
            neighborIds.push_back( route.first );
        }
    }

    return neighborIds;
}

} // namespace Domain
