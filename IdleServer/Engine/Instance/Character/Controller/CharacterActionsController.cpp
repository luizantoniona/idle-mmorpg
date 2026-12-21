#include "CharacterActionsController.h"

#include <algorithm>
#include <cmath>

#include <Domain/Action/ActionHelper.h>
#include <Engine/Instance/Character/Helper/CombatHelper.h>

namespace {
constexpr const char* IDLE_OPTION_ID = "idle";
} // namespace

namespace Engine {

CharacterActionsController::CharacterActionsController( CharacterEventBus& eventBus, CharacterMessageSender& messageSender,
                                                        Domain::Character& character,
                                                        Domain::World& world,
                                                        Manager::ActionManager& actionManager,
                                                        Manager::ItemManager& itemManager,
                                                        const Domain::ServerConfiguration& serverConfiguration ) :
    CharacterController( eventBus, messageSender ),
    _character( character ),
    _world( world ),
    _characterActions( character.actions() ),
    _actionManager( actionManager ),
    _itemManager( itemManager ),
    _serverConfiguration( serverConfiguration ) {

    _eventBus.subscribe( CharacterEventType::STAGE_LEVEL_CHANGED, [ this ]( const CharacterEvent& ) {
        refreshActions();
    } );

    _eventBus.subscribe( CharacterEventType::SKILL_LEVEL_GAINED, [ this ]( const CharacterEvent& ) {
        refreshActions();
    } );

    _eventBus.subscribe( CharacterEventType::PROGRESSION_LEVEL_GAINED, [ this ]( const CharacterEvent& ) {
        refreshActions();
    } );
}

void CharacterActionsController::onEnterWorld() {
    refreshActions();
}

void CharacterActionsController::onLeaveWorld() {
}

void CharacterActionsController::onTick() {
    const Domain::CharacterAction& currentAction = _characterActions.currentAction();

    if ( currentAction.type() == Domain::ActionType::UNKNOWN || currentAction.type() == Domain::ActionType::IDLE ) {
        return;
    }

    const Domain::CharacterActionOption option = currentAction.selectedOption();
    const int optionDuration = durationInTicks( option );

    if ( optionDuration <= 0 ) {
        return;
    }

    _characterActions.setCounter( _characterActions.counter() + 1 );

    if ( _characterActions.counter() < optionDuration ) {
        _messageSender.sendMessage( MessageSenderType::CHARACTER_ACTIONS, _characterActions.toJson() );
        return;
    }

    executeCurrentAction();

    _characterActions.setCounter( 0 );

    _messageSender.sendMessage( MessageSenderType::CHARACTER_ACTIONS, _characterActions.toJson() );
}

void CharacterActionsController::handleMessage( MessageReceiverType type, const Json::Value& payload ) {
    switch ( type ) {
    case MessageReceiverType::CHARACTER_ACTION_SET:
        handleActionSet( payload );
        break;
    default:
        break;
    }
}

void CharacterActionsController::handleActionSet( const Json::Value& payload ) {
    if ( !payload.isMember( "type" ) ) {
        return;
    }

    const Domain::ActionType actionType = static_cast<Domain::ActionType>( payload[ "type" ].asInt() );
    if ( actionType == Domain::ActionType::UNKNOWN ) {
        return;
    }

    auto& available = _characterActions.actions();
    auto it = std::find_if( available.begin(), available.end(), [ & ]( const Domain::CharacterAction& action ) {
        return action.type() == actionType;
    } );
    if ( it == available.end() ) {
        return;
    }

    const auto& options = it->options();
    if ( options.empty() ) {
        return;
    }

    if ( !payload.isMember( "option" ) || !payload[ "option" ].isString() ) {
        return;
    }
    const std::string optionId = payload[ "option" ].asString();

    const Domain::CharacterActionOption* selectedOption = nullptr;
    for ( const auto& option : options ) {
        if ( option.id() == optionId ) {
            selectedOption = &option;
            break;
        }
    }

    if ( !selectedOption || it->skillLevel() < selectedOption->minSkillLevel() ) {
        return;
    }

    Domain::CharacterAction runtimeAction = *it;
    runtimeAction.setSelectedOption( *selectedOption );

    _characterActions.setCurrentAction( runtimeAction );
    _characterActions.setDuration( durationInTicks( *selectedOption ) );
    _characterActions.setCounter( 0 );

    _messageSender.sendMessage( MessageSenderType::CHARACTER_ACTIONS, _characterActions.toJson() );
}

void CharacterActionsController::refreshActions() {
    _characterActions.clearActions();

    addIdleAction();

    const Domain::Hub* hub = _world.hubById( _character.idHub() );

    if ( hub ) {
        for ( const Domain::Action& hubAction : hub->actions() ) {
            const Domain::Action* definition = _actionManager.actionById( hubAction.type() );

            if ( !definition ) {
                continue;
            }

            const int level = actionSkillLevel( hubAction.type() );

            std::vector<Domain::CharacterActionOption> characterOptions;
            for ( const auto& option : hubAction.options() ) {
                Domain::CharacterActionOption characterOption;
                characterOption.setId( option.id() );
                characterOption.setMinSkillLevel( option.minSkillLevel() );
                characterOption.setDuration( option.duration() );
                characterOption.setExperience( option.experience() );
                characterOption.setDescription( option.description() );
                characterOption.setItemId( option.itemId() );

                const Domain::Item* item = option.itemId().empty() ? nullptr : _itemManager.itemById( option.itemId() );
                if ( item ) {
                    characterOption.setItemName( item->name() );
                    characterOption.setItemIcon( item->icon() );
                }

                characterOptions.push_back( characterOption );
            }

            if ( characterOptions.empty() ) {
                continue;
            }

            Domain::CharacterAction characterAction;
            characterAction.setType( hubAction.type() );
            characterAction.setDescription( definition->description() );
            characterAction.setArt( definition->art() );
            characterAction.setSkillLevel( level );
            characterAction.setOptions( characterOptions );

            _characterActions.addAction( characterAction );
        }
    }

    stopUnavailableAction();

    _messageSender.sendMessage( MessageSenderType::CHARACTER_ACTIONS, _characterActions.toJson() );
}

void CharacterActionsController::addIdleAction() {
    const Domain::Action* definition = _actionManager.actionById( Domain::ActionType::IDLE );

    if ( !definition ) {
        return;
    }

    Domain::CharacterActionOption idleOption;
    idleOption.setId( IDLE_OPTION_ID );
    idleOption.setMinSkillLevel( 0 );
    idleOption.setDuration( 0.0 );
    idleOption.setExperience( 0 );
    idleOption.setDescription( definition->description() );

    Domain::CharacterAction idleAction;
    idleAction.setType( Domain::ActionType::IDLE );
    idleAction.setDescription( definition->description() );
    idleAction.setOptions( std::vector<Domain::CharacterActionOption>( 1, idleOption ) );

    _characterActions.addAction( idleAction );
}

void CharacterActionsController::stopUnavailableAction() {
    const Domain::CharacterAction& currentAction = _characterActions.currentAction();

    if ( currentAction.type() == Domain::ActionType::UNKNOWN || currentAction.type() == Domain::ActionType::IDLE ) {
        return;
    }

    const std::string selectedId = currentAction.selectedOption().id();

    for ( auto& action : _characterActions.actions() ) {
        if ( action.type() != currentAction.type() ) {
            continue;
        }

        for ( const auto& option : action.options() ) {
            if ( option.id() == selectedId ) {
                return;
            }
        }
    }

    _characterActions.setCurrentAction( Domain::CharacterAction() );
    _characterActions.setDuration( 0 );
    _characterActions.setCounter( 0 );
}

int CharacterActionsController::actionSkillLevel( Domain::ActionType type ) {
    const Domain::SkillType skill = Domain::ActionHelper::skillType( type );

    if ( skill == Domain::SkillType::UNKNOWN ) {
        return _character.progression().level();
    }

    return _character.skills().skillLevel( skill );
}

void CharacterActionsController::executeCurrentAction() {
    const Domain::CharacterAction& currentAction = _characterActions.currentAction();
    const auto option = currentAction.selectedOption();

    switch ( currentAction.type() ) {
    case Domain::ActionType::TRAIN:
        executeTraining( option );
        break;

    case Domain::ActionType::MINING:
        executeGathering( option, Domain::SkillType::MINING );
        break;

    case Domain::ActionType::WOODCUTTING:
        executeGathering( option, Domain::SkillType::WOODCUTTING );
        break;

    case Domain::ActionType::FISHING:
        executeGathering( option, Domain::SkillType::FISHING );
        break;

    case Domain::ActionType::HERBALISM:
        executeGathering( option, Domain::SkillType::HERBALISM );
        break;

    default:
        break;
    }
}

void CharacterActionsController::executeTraining( const Domain::CharacterActionOption& option ) {
    auto skills = combatSkill( &_character );
    for ( const auto& skill : skills ) {
        Json::Value payload;
        payload[ "skill" ] = static_cast<int>( skill );
        payload[ "experience" ] = option.experience();

        _eventBus.publish( CharacterEvent( CharacterEventType::SKILL_EXPERIENCE_GAINED, payload ) );
    }
}

void CharacterActionsController::executeGathering( const Domain::CharacterActionOption& option, Domain::SkillType skill ) {
    if ( !option.itemId().empty() ) {
        Json::Value itemPayload;
        itemPayload[ "item" ] = option.itemId();
        itemPayload[ "amount" ] = 1;

        _eventBus.publish( CharacterEvent( CharacterEventType::ITEM_GAINED, itemPayload ) );
    }

    Json::Value experiencePayload;
    experiencePayload[ "skill" ] = static_cast<int>( skill );
    experiencePayload[ "experience" ] = option.experience();

    _eventBus.publish( CharacterEvent( CharacterEventType::SKILL_EXPERIENCE_GAINED, experiencePayload ) );
}

std::vector<Domain::SkillType> CharacterActionsController::combatSkill( Domain::Character* character ) {
    std::vector<Domain::SkillType> skills;

    const Domain::Item* weapon = character->equipment().weapon().item();
    auto weaponSkill = CombatHelper::skillTypeByItem( weapon );
    if ( weaponSkill != Domain::SkillType::UNKNOWN ) {
        skills.push_back( weaponSkill );
    }

    const Domain::Item* offHand = character->equipment().offhand().item();
    if ( offHand ) {
        auto offHandSkill = CombatHelper::skillTypeByItem( offHand );
        if ( offHandSkill != Domain::SkillType::UNKNOWN ) {
            skills.push_back( offHandSkill );
        }
    }

    return skills;
}

int CharacterActionsController::durationInTicks( const Domain::CharacterActionOption& option ) const {
    if ( option.duration() <= 0.0 ) {
        return 0;
    }

    const int ticks = static_cast<int>( std::lround( option.duration() * _serverConfiguration.tickRate() ) );

    return ( std::max )( 1, ticks );
}

} // namespace Engine
