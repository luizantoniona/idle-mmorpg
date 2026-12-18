#include "StageObjectiveController.h"

#include <algorithm>
#include <cstddef>
#include <vector>

#include <Domain/Currency/CurrencyHelper.h>

namespace Engine {

StageObjectiveController::StageObjectiveController( Domain::Stage* stage ) :
    StageController( stage ) {
}

void StageObjectiveController::onCharacterEnter( CharacterInstance* characterInstance ) {
    Domain::CharacterStage& characterStage = characterInstance->character().stage();

    const std::vector<Domain::CharacterStageObjective> restoredObjectives = characterStage.objectives();

    characterStage.setObjectives( std::vector<Domain::CharacterStageObjective>() );

    const std::vector<Domain::StageObjective> stageObjectives = _stage->objectives();

    for ( std::size_t index = 0; index < stageObjectives.size(); ++index ) {
        const Domain::StageObjective& stageObjective = stageObjectives[ index ];

        int currentAmount = index < restoredObjectives.size() ? restoredObjectives[ index ].currentAmount() : 0;
        currentAmount = ( std::min )( ( std::max )( currentAmount, 0 ), stageObjective.amount() );

        Domain::CharacterStageObjective characterObjective;

        characterObjective.setType( stageObjective.type() );
        characterObjective.setTarget( stageObjective.target() );
        characterObjective.setTargetName( stageObjective.targetName() );
        characterObjective.setStageAmount( stageObjective.amount() );
        characterObjective.setCurrentAmount( currentAmount );

        characterStage.addObjective( characterObjective );
    }

    characterInstance->publishEvent( CharacterEventType::INVENTORY_CHANGED, Json::Value() );
}

void StageObjectiveController::onCharacterExit( const std::string& sessionId ) {
}

void StageObjectiveController::onTick() {
}

void StageObjectiveController::handleMessage( CharacterInstance* characterInstance, MessageReceiverType type, const Json::Value& payload ) {
    switch ( type ) {
    case MessageReceiverType::CHARACTER_STAGE_NEXT:
        handleReward( characterInstance );
        break;
    default:
        break;
    }
}

void StageObjectiveController::handleReward( CharacterInstance* characterInstance ) {
    auto rewards = _stage->rewards();

    for ( const auto& reward : rewards ) {
        int amount = reward.amount();
        if ( amount <= 0 ) {
            continue;
        }

        Json::Value payload;
        payload[ "amount" ] = amount;

        // TODO: Change std::string to enum
        if ( reward.type() == "ITEM" ) {
            payload[ "item" ] = reward.id();

            characterInstance->publishEvent( CharacterEventType::ITEM_GAINED, payload );

        } else if ( Domain::CurrencyHelper::stringToType( reward.type() ) != Domain::CurrencyTypeEnum::UNKNOWN ) {
            payload[ "type" ] = reward.type();

            characterInstance->publishEvent( CharacterEventType::CURRENCY_GAINED, payload );
        }
    }
}

} // namespace Engine
