#include "StageCombatController.h"

#include <drogon/utils/Utilities.h>

namespace Engine {

StageCombatController::StageCombatController( Domain::Stage* stage ) :
    StageController( stage ),
    _combats(),
    _characters(),
    _characterToCombatCache(),
    _joinableRoomsSignature( "" ) {
}

void StageCombatController::onCharacterEnter( CharacterInstance* characterInstance ) {
    const std::string sessionId = characterInstance->sessionId();
    _characters[ sessionId ] = characterInstance;

    notifyCombatRooms();
}

void StageCombatController::onCharacterExit( const std::string& sessionId ) {
    auto it = _characterToCombatCache.find( sessionId );
    if ( it != _characterToCombatCache.end() ) {

        CombatInstance* combat = it->second;
        combat->removeCharacter( sessionId );
        _characterToCombatCache.erase( it );

        if ( combat->characters().empty() ) {
            _combats.erase( combat->id() );
        }

        notifyCombatRooms();
    }

    _characters.erase( sessionId );
}

void StageCombatController::onTick() {
    for ( auto it = _combats.begin(); it != _combats.end(); ) {
        CombatInstance* combat = it->second.get();
        combat->tick();

        if ( combat->isFinished() ) {
            for ( const auto& [ sessionId, _ ] : combat->characters() ) {
                _characterToCombatCache.erase( sessionId );
            }

            combat->shutdown();

            it = _combats.erase( it );

            notifyCombatRooms();

        } else {
            ++it;
        }
    }

    if ( joinableRoomsSignature() != _joinableRoomsSignature ) {
        notifyCombatRooms();
    }
}

void StageCombatController::handleMessage( CharacterInstance* characterInstance, MessageReceiverType type, const Json::Value& payload ) {
    switch ( type ) {
    case MessageReceiverType::COMBAT_ROOM_CREATE:
        createCombat( characterInstance );
        break;
    case MessageReceiverType::COMBAT_ROOM_ENTER:
        if ( payload.isMember( "roomId" ) ) {
            enterCombat( characterInstance, payload[ "roomId" ].asString() );
        }
        break;
    case MessageReceiverType::COMBAT_ROOM_EXIT:
        exitCombat( characterInstance );
        break;
    case MessageReceiverType::CHARACTER_CAST_SPELL:
    case MessageReceiverType::COMBAT_ROOM_READY: {
        auto it = _characterToCombatCache.find( characterInstance->sessionId() );
        if ( it != _characterToCombatCache.end() ) {
            it->second->handleMessage( characterInstance->sessionId(), type, payload );
        }
        break;
    }
    case MessageReceiverType::COMBAT_ROOM_AUTO:
        setAutoRepeat( characterInstance, payload[ "enabled" ].asBool() );
        break;
    default:
        break;
    }
}

std::string StageCombatController::joinableRoomsSignature() const {
    std::string signature;

    for ( const auto& [ id, combat ] : _combats ) {
        if ( combat->canJoin() ) {
            signature += id + ":" + std::to_string( combat->characters().size() ) + ";";
        }
    }

    return signature;
}

void StageCombatController::notifyCombatRooms() {
    _joinableRoomsSignature = joinableRoomsSignature();

    Json::Value payload;
    Json::Value combatArray( Json::arrayValue );

    for ( const auto& [ id, combat ] : _combats ) {
        if ( combat->canJoin() ) {
            combatArray.append( combat->instanceToJson() );
        }
    }

    payload[ "combatInstances" ] = combatArray;

    for ( const auto& [ sessionId, character ] : _characters ) {
        if ( _characterToCombatCache.find( sessionId ) != _characterToCombatCache.end() ) {
            continue;
        }

        character->sendMessage( MessageSenderType::COMBAT_ROOMS, payload );
    }
}

void StageCombatController::createCombat( CharacterInstance* characterInstance ) {
    const std::string sessionId = characterInstance->sessionId();

    if ( _characterToCombatCache.find( sessionId ) != _characterToCombatCache.end() ) {
        return;
    }

    std::string roomId = drogon::utils::getUuid();

    auto combatInstance = std::make_unique<CombatInstance>( _stage, roomId, characterInstance->character().name() );
    CombatInstance* combatInstancePtr = combatInstance.get();

    combatInstancePtr->addCharacter( sessionId, characterInstance );
    _characterToCombatCache[ sessionId ] = combatInstancePtr;
    _combats.emplace( roomId, std::move( combatInstance ) );

    notifyCombatRooms();
}

void StageCombatController::enterCombat( CharacterInstance* characterInstance, const std::string& roomId ) {
    const std::string sessionId = characterInstance->sessionId();

    if ( _characterToCombatCache.find( sessionId ) != _characterToCombatCache.end() ) {
        return;
    }

    auto it = _combats.find( roomId );
    if ( it == _combats.end() ) {
        return;
    }

    CombatInstance* combat = it->second.get();

    if ( !combat->canJoin() ) {
        return;
    }

    combat->addCharacter( sessionId, characterInstance );
    _characterToCombatCache[ sessionId ] = combat;

    notifyCombatRooms();
}

void StageCombatController::exitCombat( CharacterInstance* characterInstance ) {
    const std::string sessionId = characterInstance->sessionId();

    auto it = _characterToCombatCache.find( sessionId );
    if ( it == _characterToCombatCache.end() ) {
        return;
    }

    CombatInstance* combat = it->second;
    combat->removeCharacter( sessionId );
    _characterToCombatCache.erase( it );

    notifyCombatRooms();
}

void StageCombatController::setAutoRepeat( CharacterInstance* characterInstance, bool enabled ) {
    Domain::CharacterCombat& characterCombat = characterInstance->character().combat();

    characterCombat.setAutoRepeat( enabled );

    characterInstance->sendMessage( MessageSenderType::CHARACTER_COMBAT, characterCombat.toJson() );

    if ( !enabled ) {
        return;
    }

    auto it = _characterToCombatCache.find( characterInstance->sessionId() );

    if ( it == _characterToCombatCache.end() ) {
        return;
    }

    Json::Value readyPayload;
    readyPayload[ "ready" ] = true;

    it->second->handleMessage( characterInstance->sessionId(), MessageReceiverType::COMBAT_ROOM_READY, readyPayload );
}

} // namespace Engine
