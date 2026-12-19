#include "CharacterCombatController.h"

#include <Engine/Instance/Character/Helper/CombatHelper.h>

namespace Engine {

CharacterCombatController::CharacterCombatController( CharacterEventBus& eventBus, CharacterMessageSender& messageSender,
                                                      Domain::Character& character,
                                                      const Domain::ServerConfiguration& serverConfiguration ) :
    CharacterController( eventBus, messageSender ),
    _character( character ),
    _characterCombat( character.combat() ),
    _serverConfiguration( serverConfiguration ) {

    _eventBus.subscribe( CharacterEventType::COMBAT_ENTER, [ this ]( const CharacterEvent& event ) {
        onCombatEnter( event );
    } );

    _eventBus.subscribe( CharacterEventType::COMBAT_EXIT, [ this ]( const CharacterEvent& event ) {
        onCombatExit( event );
    } );

    _eventBus.subscribe( CharacterEventType::ITEM_EQUIPPED, [ this ]( const CharacterEvent& event ) {
        onItemEquipped( event );
    } );

    _eventBus.subscribe( CharacterEventType::SKILL_LEVEL_GAINED, [ this ]( const CharacterEvent& event ) {
        onSkillLeveledUp( event );
    } );

    _eventBus.subscribe( CharacterEventType::SKILL_NODE_BOUGHT, [ this ]( const CharacterEvent& ) {
        recomputeCombatAttributes();
    } );
}

void CharacterCombatController::onEnterWorld() {
    recomputeCombatAttributes();
}

void CharacterCombatController::onLeaveWorld() {
}

void CharacterCombatController::onTick() {
}

void CharacterCombatController::handleMessage( MessageReceiverType type, const Json::Value& payload ) {
}

void CharacterCombatController::onCombatEnter( const CharacterEvent& event ) {
    _characterCombat.setIsInCombat( true );
    _characterCombat.setAttackCounter( 0 );
    _messageSender.sendMessage( MessageSenderType::CHARACTER_COMBAT, _characterCombat.toJson() );
}

void CharacterCombatController::onCombatExit( const CharacterEvent& event ) {
    _characterCombat.setIsInCombat( false );
    _characterCombat.setAttackCounter( 0 );
    _messageSender.sendMessage( MessageSenderType::CHARACTER_COMBAT, _characterCombat.toJson() );
}

void CharacterCombatController::onItemEquipped( const CharacterEvent& event ) {
    recomputeCombatAttributes();
}

void CharacterCombatController::onSkillLeveledUp( const CharacterEvent& event ) {
    recomputeCombatAttributes();
}

void CharacterCombatController::recomputeCombatAttributes() {
    auto& equipment = _character.equipment();
    auto& skills = _character.skills();

    _characterCombat.clearAttributes();

    const Domain::Item* weaponItem = equipment.weapon().item();
    const Domain::Item* offhandItem = equipment.offhand().item();

    std::vector<const Domain::Item*> items = {
        equipment.helmet().item(),
        equipment.armor().item(),
        equipment.leg().item(),
        equipment.boot().item(),
        weaponItem,
        offhandItem,
        equipment.amulet().item(),
        equipment.ring().item(),
    };

    double attack = 1.0;
    double defense = 0.0;

    for ( const Domain::Item* item : items ) {
        if ( !item ) {
            continue;
        }

        attack += item->combat().attack();
        defense += item->combat().defense();
    }

    Domain::SkillType weaponSkill = CombatHelper::skillTypeByItem( weaponItem );
    if ( auto* skill = skills.skill( weaponSkill ) ) {
        attack += skill->level() * 0.5;
    }

    double speed = CombatHelper::attackSpeedByItem( weaponItem );

    _characterCombat.setAttack( attack );
    _characterCombat.setDefense( defense );
    _characterCombat.setAttackBonus( CombatHelper::skillTreeBonus( _character, Domain::SkillNodeEffectType::ATTACK_BONUS ) );
    _characterCombat.setDefenseBonus( CombatHelper::skillTreeBonus( _character, Domain::SkillNodeEffectType::DEFENSE_BONUS ) );
    _characterCombat.setAttackInterval( speed );
    _characterCombat.setAttackDuration( speed * _serverConfiguration.tickRate() );

    _messageSender.sendMessage( MessageSenderType::CHARACTER_COMBAT, _characterCombat.toJson() );
}

} // namespace Engine
