#include "CombatInstance.h"

#include <cmath>
#include <iostream>

#include <Engine/Manager/Server/ServerConfigurationManager.h>
#include <Shared/Commons/Singleton.h>

namespace {

std::string stateToString( const Engine::CombatState state ) {
    switch ( state ) {
    case Engine::CombatState::WAITING:
        return "WAITING";
    case Engine::CombatState::RUNNING:
        return "RUNNING";
    case Engine::CombatState::FINISHED:
        return "FINISHED";
    }

    return "WAITING";
}

} // namespace

namespace Engine {

CombatInstance::CombatInstance( Domain::Stage* stage, const std::string& id, const std::string& name ) :
    _id( id ),
    _name( name ),
    _result( "" ),
    _stage( stage ),
    _characters(),
    _ready(),
    _creatures(),
    _state( CombatState::WAITING ),
    _restCounter( 0 ),
    _closed( false ) {

    _combatController = std::make_unique<CombatController>();
}

CombatInstance::~CombatInstance() = default;

std::string CombatInstance::id() const {
    return _id;
}

const std::unordered_map<std::string, CharacterInstance*>& CombatInstance::characters() const {
    return _characters;
}

bool CombatInstance::canJoin() const {
    return _state == CombatState::WAITING && !_closed;
}

bool CombatInstance::isFinished() const {
    return _closed || _characters.empty();
}

Json::Value CombatInstance::instanceToJson() const {
    Json::Value root;
    root[ "id" ] = _id;
    root[ "name" ] = _name;
    root[ "state" ] = stateToString( _state );
    root[ "characters" ] = static_cast<int>( _characters.size() );
    return root;
}

Json::Value CombatInstance::combatToJson() const {
    Json::Value values;
    values[ "state" ] = stateToString( _state );
    values[ "result" ] = _result;

    Json::Value charactersJson( Json::arrayValue );
    for ( const auto& [ sessionId, character ] : _characters ) {
        Json::Value characterJson = character->character().toJson();

        Json::Value combatJson = character->character().combat().toJson();
        for ( const auto& key : combatJson.getMemberNames() ) {
            characterJson[ key ] = combatJson[ key ];
        }

        Json::Value vitalsJson = character->character().vitals().toJson();
        for ( const auto& key : vitalsJson.getMemberNames() ) {
            characterJson[ key ] = vitalsJson[ key ];
        }

        auto readyIterator = _ready.find( sessionId );
        characterJson[ "ready" ] = readyIterator != _ready.end() && readyIterator->second;

        charactersJson.append( characterJson );
    }
    values[ "characters" ] = charactersJson;

    Json::Value creaturesJson( Json::arrayValue );
    for ( const auto& creature : _creatures ) {
        Json::Value creatureJson;
        creatureJson[ "name" ] = creature->name();
        creatureJson[ "id" ] = creature->combatId();
        creatureJson[ "size" ] = creature->size();
        creatureJson[ "art" ] = creature->art().toJson();
        creatureJson[ "combat" ] = creature->combat().toJson();
        creatureJson[ "vitals" ] = creature->vitals().toJson();
        creaturesJson.append( creatureJson );
    }
    values[ "creatures" ] = creaturesJson;

    return values;
}

void CombatInstance::addCharacter( const std::string& sessionId, CharacterInstance* characterInstance ) {
    _characters[ sessionId ] = characterInstance;
    _ready[ sessionId ] = characterInstance->character().combat().autoRepeat();

    characterInstance->character().combat().setIsFighting( false );

    Json::Value enterCombatPayload;
    characterInstance->publishEvent( CharacterEventType::COMBAT_ENTER, enterCombatPayload );
}

void CombatInstance::removeCharacter( const std::string& sessionId ) {
    auto it = _characters.find( sessionId );
    if ( it == _characters.end() ) {
        return;
    }

    it->second->character().combat().setIsFighting( false );

    Json::Value exitCombatPayload;
    it->second->publishEvent( CharacterEventType::COMBAT_EXIT, exitCombatPayload );

    _ready.erase( sessionId );
    _characters.erase( sessionId );
}

void CombatInstance::shutdown() {
    for ( auto& [ sessionId, characterInstance ] : _characters ) {
        characterInstance->character().combat().setIsFighting( false );

        Json::Value exitCombatPayload;
        characterInstance->publishEvent( CharacterEventType::COMBAT_EXIT, exitCombatPayload );
    }

    _characters.clear();
    _ready.clear();
    _creatures.clear();
}

void CombatInstance::tick() {
    if ( isFinished() ) {
        return;
    }

    switch ( _state ) {
    case CombatState::WAITING:
        tickWaiting();
        break;
    case CombatState::RUNNING:
        tickRunning();
        break;
    case CombatState::FINISHED:
        tickFinished();
        break;
    }

    notifyCombat();
}

void CombatInstance::handleMessage( const std::string& sessionId, MessageReceiverType type, const Json::Value& payload ) {
    switch ( type ) {
    case MessageReceiverType::COMBAT_ROOM_READY:
        if ( _state != CombatState::WAITING || _characters.find( sessionId ) == _characters.end() ) {
            return;
        }

        _ready[ sessionId ] = payload[ "ready" ].asBool();
        break;

    case MessageReceiverType::CHARACTER_CAST_SPELL:
        castSpell( sessionId, payload[ "id" ].asString() );
        break;

    default:
        break;
    }
}

void CombatInstance::tickWaiting() {
    if ( canStartRound() ) {
        startRound();
    }
}

void CombatInstance::tickRunning() {
    processCharatersTurn();

    processCreaturesTurn();

    if ( allCreaturesDead() ) {
        std::cout << "CombatInstance::tickRunning [VICTORY] [ID] " << _id << std::endl;

        std::vector<Domain::Creature*> creatures;

        for ( const auto& creature : _creatures ) {
            creatures.push_back( creature.get() );
        }

        _combatController->computeCharactersLoot( _characters, creatures );
        _combatController->computeCharactersExperience( _characters, creatures );

        finishRound( "VICTORY" );
        return;
    }

    if ( !firstAliveCharacter() ) {
        std::cout << "CombatInstance::tickRunning [DEFEAT] [ID] " << _id << std::endl;

        finishRound( "DEFEAT" );
    }
}

void CombatInstance::tickFinished() {
    if ( _restCounter > 0 ) {
        --_restCounter;
        return;
    }

    if ( _result == "VICTORY" && shouldRepeat() ) {
        resetRound();
        return;
    }

    _closed = true;
}

bool CombatInstance::canStartRound() const {
    bool anyAlive = false;

    for ( const auto& [ sessionId, characterInstance ] : _characters ) {
        if ( characterInstance->character().vitals().health() <= 0 ) {
            continue;
        }

        anyAlive = true;

        auto readyIterator = _ready.find( sessionId );

        if ( readyIterator == _ready.end() || !readyIterator->second ) {
            return false;
        }
    }

    return anyAlive;
}

bool CombatInstance::shouldRepeat() const {
    bool anyAlive = false;

    for ( const auto& [ sessionId, characterInstance ] : _characters ) {
        if ( !characterInstance->character().combat().autoRepeat() ) {
            return false;
        }

        if ( characterInstance->character().vitals().health() > 0 ) {
            anyAlive = true;
        }
    }

    return anyAlive;
}

void CombatInstance::startRound() {
    spawnCreatures();

    _state = CombatState::RUNNING;
    _result = "";

    for ( auto& [ sessionId, characterInstance ] : _characters ) {
        if ( characterInstance->character().vitals().health() <= 0 ) {
            continue;
        }

        characterInstance->character().combat().setIsFighting( true );
        characterInstance->character().combat().setAttackCounter( 0 );
    }
}

void CombatInstance::finishRound( const std::string& result ) {
    _state = CombatState::FINISHED;
    _result = result;

    for ( auto& [ sessionId, characterInstance ] : _characters ) {
        characterInstance->character().combat().setIsFighting( false );
    }

    if ( result == "DEFEAT" ) {
        _restCounter = 0;
        return;
    }

    auto& configuration = Commons::Singleton<Manager::ServerConfigurationManager>::instance();
    _restCounter = static_cast<int>( std::lround( configuration.combat().restSeconds() * configuration.server().tickRate() ) );
}

void CombatInstance::resetRound() {
    _state = CombatState::WAITING;
    _result = "";
    _creatures.clear();

    for ( auto& [ sessionId, characterInstance ] : _characters ) {
        _ready[ sessionId ] = characterInstance->character().combat().autoRepeat();
    }
}

void CombatInstance::notifyCombat() {
    Json::Value payload;

    payload[ "combat" ] = combatToJson();

    for ( const auto& [ sessionId, character ] : _characters ) {
        character->sendMessage( MessageSenderType::COMBAT, payload );
    }
}

void CombatInstance::spawnCreatures() {
    _creatures.clear();

    const auto& stageCreatures = _stage->creatures();
    const int tickRate = Commons::Singleton<Manager::ServerConfigurationManager>::instance().server().tickRate();

    for ( const auto& stageCreature : stageCreatures ) {

        for ( int i = 0; i < stageCreature.amount(); ++i ) {
            auto creatureInstance = std::make_unique<Domain::Creature>( *stageCreature.creature() );

            creatureInstance->setCombatId( _creatures.size() );
            creatureInstance->combat().setAttackCounter( 0 );
            creatureInstance->combat().setAttackDuration( static_cast<int>( std::lround( creatureInstance->combat().attackSpeed() * tickRate ) ) );

            _creatures.push_back( std::move( creatureInstance ) );
        }
    }

    std::cout << "CombatInstance::spawnCreatures [ID] " << _id << " Spawned creatures: " << _creatures.size() << std::endl;
}

void CombatInstance::castSpell( const std::string& sessionId, const std::string& idSpell ) {
    if ( _state != CombatState::RUNNING ) {
        return;
    }

    auto characterIterator = _characters.find( sessionId );
    if ( characterIterator == _characters.end() ) {
        return;
    }

    Domain::CharacterSpell* characterSpell = characterIterator->second->character().spells().spellById( idSpell );
    if ( !characterSpell ) {
        return;
    }

    _combatController->resolveCharacterSpell( *characterIterator->second, *characterSpell, firstAliveCreature() );
}

void CombatInstance::processCharatersTurn() {
    for ( auto& [ sessionId, characterInstance ] : _characters ) {

        if ( characterInstance->character().vitals().health() <= 0 ) {
            continue;
        }

        Domain::Creature* target = firstAliveCreature();
        if ( !target ) {
            continue;
        }

        _combatController->resolveCharacterAttack( *characterInstance, *target );
    }
}

void CombatInstance::processCreaturesTurn() {
    for ( auto& creature : _creatures ) {

        if ( creature->vitals().health() <= 0 ) {
            continue;
        }

        CharacterInstance* target = firstAliveCharacter();
        if ( !target ) {
            continue;
        }

        _combatController->resolveCreatureAttack( *creature, *target );
    }
}

bool CombatInstance::allCreaturesDead() const {
    for ( const auto& creature : _creatures ) {
        if ( creature->vitals().health() > 0 ) {
            return false;
        }
    }

    return true;
}

Domain::Creature* CombatInstance::firstAliveCreature() {
    for ( auto& creature : _creatures ) {
        if ( creature->vitals().health() > 0 ) {
            return creature.get();
        }
    }

    return nullptr;
}

CharacterInstance* CombatInstance::firstAliveCharacter() {
    for ( auto& [ sessionId, character ] : _characters ) {
        if ( character->character().vitals().health() > 0 ) {
            return character;
        }
    }

    return nullptr;
}

} // namespace Engine
