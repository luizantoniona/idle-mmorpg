#include "CharacterStageController.h"

#include <algorithm>
#include <utility>

namespace Engine {

CharacterStageController::CharacterStageController( CharacterEventBus& eventBus, CharacterMessageSender& messageSender,
                                                    Domain::Character& character ) :
    CharacterController( eventBus, messageSender ),
    _character( character ) {

    _eventBus.subscribe( CharacterEventType::CREATURE_KILLED, [ this ]( const CharacterEvent& event ) {
        onCreatureKilled( event );
    } );

    _eventBus.subscribe( CharacterEventType::INVENTORY_CHANGED, [ this ]( const CharacterEvent& event ) {
        onInventoryChanged( event );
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

    std::vector<std::pair<std::string, int>> deliveries;

    for ( const auto& objective : characterStage.objectives() ) {
        if ( objective.type() == "COLLECT" ) {
            deliveries.emplace_back( objective.target(), objective.stageAmount() );
        }
    }

    characterStage.setStageLevel( characterStage.stageLevel() + 1 );
    characterStage.setCompleted( false );
    characterStage.setObjectives( std::vector<Domain::CharacterStageObjective>() );

    _eventBus.publish( CharacterEvent( CharacterEventType::STAGE_LEVEL_CHANGED, Json::Value() ) );

    _messageSender.sendMessage( MessageSenderType::CHARACTER_STAGE, characterStage.toJson() );

    for ( const auto& [ itemId, amount ] : deliveries ) {
        Json::Value payload;
        payload[ "item" ] = itemId;
        payload[ "amount" ] = amount;

        _eventBus.publish( CharacterEvent( CharacterEventType::ITEM_CONSUMED, payload ) );
    }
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

void CharacterStageController::onInventoryChanged( const CharacterEvent& event ) {
    Domain::CharacterStage& characterStage = _character.stage();

    bool hasCollectObjective = false;
    bool changed = false;

    for ( auto& objective : characterStage.objectives() ) {
        if ( objective.type() != "COLLECT" ) {
            continue;
        }

        hasCollectObjective = true;

        const Domain::CharacterInventoryItem* inventoryItem = _character.inventory().itemById( objective.target() );
        const int owned = inventoryItem ? inventoryItem->amount() : 0;
        const int currentAmount = ( std::min )( owned, objective.stageAmount() );

        if ( currentAmount != objective.currentAmount() ) {
            objective.setCurrentAmount( currentAmount );
            changed = true;
        }
    }

    if ( !hasCollectObjective ) {
        return;
    }

    const bool completed = allObjectivesMet();

    if ( completed != characterStage.completed() ) {
        characterStage.setCompleted( completed );
        changed = true;
    }

    if ( changed ) {
        _messageSender.sendMessage( MessageSenderType::CHARACTER_STAGE, characterStage.toJson() );
    }
}

bool CharacterStageController::allObjectivesMet() const {
    for ( const auto& objective : _character.stage().objectives() ) {
        if ( objective.currentAmount() < objective.stageAmount() ) {
            return false;
        }
    }

    return true;
}

void CharacterStageController::updateStageCompletion() {
    Domain::CharacterStage& characterStage = _character.stage();

    if ( !allObjectivesMet() ) {
        return;
    }

    characterStage.setCompleted( true );
    _messageSender.sendMessage( MessageSenderType::CHARACTER_STAGE, characterStage.toJson() );
}

} // namespace Engine
