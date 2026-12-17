#include "World.h"

namespace Domain {

World::World() :
    _hubs() {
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
    return _hubs.empty() ? nullptr : _hubs.front().get();
}

} // namespace Domain
