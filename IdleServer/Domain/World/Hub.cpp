#include "Hub.h"

#include <algorithm>
#include <utility>

namespace Domain {

Hub::Hub() :
    _stages(),
    _actions(),
    _hotspots(),
    _sceneLayers(),
    _unlockCosts(),
    _unlockRequirements(),
    _id( "" ),
    _name( "" ),
    _description( "" ),
    _unlockMinLevel( 1 ),
    _heroX( 0 ),
    _heroY( 0 ),
    _mapX( 500 ),
    _mapY( 300 ),
    _hasUnlock( false ),
    _hasHero( false ) {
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

int Hub::lastStageLevel() const {
    int lastLevel = 0;

    for ( const auto& stage : _stages ) {
        lastLevel = std::max( lastLevel, stage->level() );
    }

    return lastLevel;
}

bool Hub::hasUnlock() const {
    return _hasUnlock;
}

void Hub::setHasUnlock( bool hasUnlock ) {
    _hasUnlock = hasUnlock;
}

int Hub::unlockMinLevel() const {
    return _unlockMinLevel;
}

void Hub::setUnlockMinLevel( int unlockMinLevel ) {
    _unlockMinLevel = unlockMinLevel;
}

const std::vector<HubCost>& Hub::unlockCosts() const {
    return _unlockCosts;
}

void Hub::addUnlockCost( const HubCost& cost ) {
    _unlockCosts.push_back( cost );
}

const std::vector<HubRequirement>& Hub::unlockRequirements() const {
    return _unlockRequirements;
}

void Hub::addUnlockRequirement( const HubRequirement& requirement ) {
    _unlockRequirements.push_back( requirement );
}

int Hub::mapX() const {
    return _mapX;
}

int Hub::mapY() const {
    return _mapY;
}

void Hub::setMapPosition( int x, int y ) {
    _mapX = x;
    _mapY = y;
}

const std::vector<Action>& Hub::actions() const {
    return _actions;
}

void Hub::setActions( const std::vector<Action>& actions ) {
    _actions = actions;
}

const std::vector<std::unique_ptr<HubHotspot>>& Hub::hotspots() const {
    return _hotspots;
}

void Hub::setHotspots( std::vector<std::unique_ptr<HubHotspot>> hotspots ) {
    _hotspots = std::move( hotspots );
}

const std::vector<HubSceneLayer>& Hub::sceneLayers() const {
    return _sceneLayers;
}

void Hub::setSceneLayers( const std::vector<HubSceneLayer>& sceneLayers ) {
    _sceneLayers = sceneLayers;
}

bool Hub::hasHero() const {
    return _hasHero;
}

int Hub::heroX() const {
    return _heroX;
}

int Hub::heroY() const {
    return _heroY;
}

void Hub::setHero( int x, int y ) {
    _heroX = x;
    _heroY = y;
    _hasHero = true;
}

} // namespace Domain
