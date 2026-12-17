#include "Hub.h"

namespace Domain {

Hub::Hub() :
    _stages(),
    _id( "" ),
    _name( "" ),
    _description( "" ) {
}

std::string Hub::id() const {
    return _id;
}

void Hub::setId( const std::string& id ) {
    _id = id;
}

std::string Hub::name() const {
    return _name;
}

void Hub::setName( const std::string& name ) {
    _name = name;
}

std::string Hub::description() const {
    return _description;
}

void Hub::setDescription( const std::string& description ) {
    _description = description;
}

std::vector<std::unique_ptr<Stage>>& Hub::stages() {
    return _stages;
}

const std::vector<std::unique_ptr<Stage>>& Hub::stages() const {
    return _stages;
}

void Hub::addStage( std::unique_ptr<Stage> stage ) {
    _stages.push_back( std::move( stage ) );
}

Stage* Hub::stageByLevel( int stageLevel ) {
    for ( const auto& stage : _stages ) {
        if ( stage->level() == stageLevel ) {
            return stage.get();
        }
    }
    return nullptr;
}

bool Hub::hasStageByLevel( int stageLevel ) const {
    for ( const auto& stage : _stages ) {
        if ( stage->level() == stageLevel ) {
            return true;
        }
    }
    return false;
}

} // namespace Domain
