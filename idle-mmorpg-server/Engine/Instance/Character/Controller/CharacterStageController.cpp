#include "CharacterStageController.h"

namespace Engine {

CharacterStageController::CharacterStageController( CharacterEventBus& eventBus, CharacterMessageSender& messageSender,
                                                    Domain::Character& character ) :
    CharacterController( eventBus, messageSender ),
    _character( character ) {

    _eventBus.subscribe( CharacterEventType::CREATURE_KILLED, [ this ]( const CharacterEvent& event ) {
        onCreatureKilled( event );
    } );
}

void CharacterStageController::onEnterWorld() {
    _messageSender.sendMessage( MessageSenderType::CHARACTER_STAGE, _character.stage().toJson() );
}

void CharacterStageController::onLeaveWorld() {
}

void CharacterStageController::onTick() {
}

void CharacterStageController::handleMessage( MessageReceiverType type, const Json::Value& payload ) {
    switch ( type ) {
    case MessageReceiverType::CHARACTER_STAGE_NEXT:
        handleNextStage();
        break;
    default:
        break;
    }
}

void CharacterStageController::handleNextStage() {
    Domain::CharacterStage& characterStage = _character.stage();

    characterStage.setStageLevel( characterStage.stageLevel() + 1 );
    characterStage.setCompleted( false );
    characterStage.setObjectives( std::vector<Domain::CharacterStageObjective>() );

    _eventBus.publish( CharacterEvent( CharacterEventType::STAGE_LEVEL_CHANGED, Json::Value() ) );

    _messageSender.sendMessage( MessageSenderType::CHARACTER_STAGE, characterStage.toJson() );
}

void CharacterStageController::onCreatureKilled( const CharacterEvent& event ) {
    const Json::Value& payload = event.payload();
    if ( !payload.isMember( "creature" ) ) {
        return;
    }

    const std::string creatureId = payload[ "creature" ].asString();

    bool updated = false;

    auto& objectives = _character.stage().objectives();

    for ( auto& objective : objectives ) {
        // TODO: Change type from string to enum
        if ( objective.type() != "KILL" ) {
            continue;
        }

        if ( objective.target() != creatureId ) {
            continue;
        }

        int current = objective.currentAmount();
        int required = objective.stageAmount();

        if ( current >= required ) {
            continue;
        }

        objective.setCurrentAmount( current + 1 );
        updated = true;
    }

    if ( updated ) {
        updateStageCompletion();
    }
}

void CharacterStageController::updateStageCompletion() {
    Domain::CharacterStage& characterStage = _character.stage();

    for ( const auto& objective : characterStage.objectives() ) {
        if ( objective.currentAmount() < objective.stageAmount() ) {
            return;
        }
    }

    characterStage.setCompleted( true );
    _messageSender.sendMessage( MessageSenderType::CHARACTER_STAGE, characterStage.toJson() );
}

} // namespace Engine
