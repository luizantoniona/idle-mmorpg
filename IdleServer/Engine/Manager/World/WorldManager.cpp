#include "WorldManager.h"

#include <chrono>

#include <Domain/Character/Character.h>
#include <Engine/Instance/Character/CharacterInstance.h>
#include <Engine/Instance/World/Command/AddCharacterCommand.h>
#include <Engine/Instance/World/Command/CharacterMessageCommand.h>
#include <Engine/Instance/World/Command/RemoveCharacterCommand.h>
#include <Engine/Manager/Server/ServerConfigurationManager.h>
#include <Shared/Commons/Singleton.h>

#include "WorldFactory.h"

namespace Manager {

WorldManager::WorldManager() :
    _running( false ),
    _thread(),
    _world( nullptr ),
    _worldInstance( nullptr ) {
}

WorldManager::~WorldManager() {
}

Engine::WorldInstance* WorldManager::worldInstance() {
    return _worldInstance.get();
}

void WorldManager::initialize( const std::string& mapPath ) {
    if ( !_world ) {
        _world = Manager::WorldFactory::createWorld( mapPath );
    }

    if ( !_worldInstance ) {
        _worldInstance.reset( new Engine::WorldInstance( _world.get() ) );
    }

    if ( _running ) {
        return;
    }

    const int tick = Commons::Singleton<Manager::ServerConfigurationManager>::instance().server().tickRate();
    const int msPerTick = 1000 / tick;

    _running = true;
    _thread = std::thread( [ this, msPerTick ]() {
        using clock = std::chrono::steady_clock;
        auto nextTick = clock::now();

        while ( _running ) {
            nextTick += std::chrono::milliseconds( msPerTick );

            _worldInstance->tick();

            std::this_thread::sleep_until( nextTick );
        }
    } );
}

void WorldManager::finalize() {
    _running = false;

    if ( _thread.joinable() ) {
        _thread.join();
    }

    if ( _worldInstance ) {
        _worldInstance->saveAll();
    }
}

std::string WorldManager::startingHubId() const {
    if ( !_world ) {
        return "";
    }

    const Domain::Hub* hub = _world->startingHub();

    return hub ? hub->id() : "";
}

void WorldManager::addCharacter( const std::string& sessionId, std::unique_ptr<Domain::Character> character, std::function<void( bool )> onResult ) {
    if ( _world && character && !_world->hubById( character->idHub() ) && _world->startingHub() ) {
        character->setIdHub( _world->startingHub()->id() );
    }

    std::unique_ptr<Engine::CharacterInstance> characterInstance = std::make_unique<Engine::CharacterInstance>( std::move( character ), *_world );

    _worldInstance->enqueueCommand( std::make_unique<Engine::AddCharacterCommand>( sessionId, std::move( characterInstance ), std::move( onResult ) ) );
}

void WorldManager::removeCharacter( const std::string& sessionId, const int idCharacter ) {
    _worldInstance->enqueueCommand( std::make_unique<Engine::RemoveCharacterCommand>( sessionId, idCharacter ) );
}

void WorldManager::handleMessage( const std::string& sessionId, const Engine::MessageReceiverType type, const Json::Value& payload ) {
    _worldInstance->enqueueCommand( std::make_unique<Engine::CharacterMessageCommand>( sessionId, type, payload ) );
}

} // namespace Manager
