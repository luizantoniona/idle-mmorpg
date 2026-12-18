#include "CombatController.h"

#include <algorithm>
#include <cmath>

#include <Domain/Currency/CurrencyHelper.h>
#include <Engine/Instance/Character/Helper/CombatHelper.h>

namespace Engine {

CombatController::CombatController( Manager::ServerConfigurationManager& serverManager ) :
    _serverManager( serverManager ) {
}

CombatController::~CombatController() = default;

bool CombatController::resolveCharacterSpell( CharacterInstance& caster, Domain::CharacterSpell& characterSpell, Domain::Creature* target ) {
    Domain::Spell* spell = characterSpell.spell();

    if ( !spell || !characterSpell.isReady() ) {
        return false;
    }

    auto& vitals = caster.character().vitals();

    if ( vitals.health() <= 0 || vitals.mana() < spell->manaCost() ) {
        return false;
    }

    if ( !CombatHelper::hasSpellNode( caster.character(), *spell ) || !CombatHelper::isSkillActive( caster.character(), spell->skill() ) ) {
        return false;
    }

    const std::string effectType = spell->effect().type();
    double experience = 0.0;

    if ( effectType == "damage" ) {
        if ( !target || target->vitals().health() <= 0 ) {
            return false;
        }

        experience = ( std::min )( spell->effect().value(), target->vitals().health() );
        target->vitals().setHealth( ( std::max )( 0.0, target->vitals().health() - spell->effect().value() ) );

    } else if ( effectType == "heal" ) {
        experience = ( std::min )( spell->effect().value(), vitals.maxHealth() - vitals.health() );

        Json::Value healPayload;
        healPayload[ "value" ] = spell->effect().value();
        caster.publishEvent( CharacterEventType::VITAL_HEALTH_CHANGED, healPayload );

    } else {
        return false;
    }

    Json::Value experiencePayload;
    experiencePayload[ "skill" ] = static_cast<int>( spell->skill() );
    experiencePayload[ "experience" ] = ( std::max )( 1.0, experience );
    caster.publishEvent( CharacterEventType::SKILL_EXPERIENCE_GAINED, experiencePayload );

    Json::Value manaPayload;
    manaPayload[ "value" ] = -static_cast<double>( spell->manaCost() );
    caster.publishEvent( CharacterEventType::VITAL_MANA_CHANGED, manaPayload );

    characterSpell.setCount( 0 );

    return true;
}

void CombatController::resolveCharacterAttack( CharacterInstance& attacker, Domain::Creature& target ) {
    auto& attackerCombat = attacker.character().combat();

    if ( attackerCombat.attackCounter() < attackerCombat.attackDuration() ) {
        attackerCombat.setAttackCounter( attackerCombat.attackCounter() + 1 );
        return;
    }

    if ( attacker.character().vitals().health() <= 0 || attacker.character().vitals().stamina() <= 0 ) {
        return;
    }

    if ( target.vitals().health() <= 0 ) {
        return;
    }

    Json::Value staminaPayload;
    staminaPayload[ "value" ] = -1.0;
    attacker.publishEvent( CharacterEventType::VITAL_STAMINA_CHANGED, staminaPayload );

    double attack = attackerCombat.attack() + CombatHelper::skillTreeBonus( attacker.character(), Domain::SkillNodeEffectType::ATTACK_BONUS );
    double defense = target.combat().defense();

    double damage = ( attack * attack ) / ( std::max )( 1.0, attack + defense );

    double targetHealth = target.vitals().health();
    double effectiveDamage = ( std::min )( damage, targetHealth );

    double newHealth = ( std::max )( 0.0, targetHealth - damage );
    target.vitals().setHealth( newHealth );

    attackerCombat.setAttackCounter( 0 );

    const Domain::Item* weapon = attacker.character().equipment().weapon().item();
    Domain::SkillType skill = CombatHelper::skillTypeByItem( weapon );
    if ( skill != Domain::SkillType::UNKNOWN ) {
        Json::Value xpPayload;
        xpPayload[ "skill" ] = static_cast<int>( skill );
        xpPayload[ "experience" ] = ( std::max )( 1.0, effectiveDamage );
        attacker.publishEvent( CharacterEventType::SKILL_EXPERIENCE_GAINED, xpPayload );
    }
}

void CombatController::resolveCreatureAttack( Domain::Creature& attacker, CharacterInstance& target ) {
    auto& attackerCombat = attacker.combat();

    if ( attackerCombat.attackCounter() < attackerCombat.attackDuration() ) {
        attackerCombat.setAttackCounter( attackerCombat.attackCounter() + 1 );
        return;
    }

    if ( attacker.vitals().health() <= 0 ) {
        return;
    }

    if ( target.character().vitals().health() <= 0 ) {
        return;
    }

    double attack = attackerCombat.attack();
    double defense = target.character().combat().defense() + CombatHelper::skillTreeBonus( target.character(), Domain::SkillNodeEffectType::DEFENSE_BONUS );

    double damage = ( attack * attack ) / ( std::max )( 1.0, attack + defense );

    attackerCombat.setAttackCounter( 0 );

    const Domain::Item* offhand = target.character().equipment().offhand().item();
    const Domain::ItemCategory* offhandCategory = offhand ? offhand->categoryDefinition() : nullptr;

    if ( offhandCategory && offhandCategory->blocks() ) {

        const Domain::SkillType blockSkill = offhandCategory->skill();

        int blockLevel = target.character().skills().skillLevel( blockSkill );

        double blockChance = blockLevel / ( blockLevel + attack );
        blockChance = ( std::min )( 0.75, blockChance );

        double roll = static_cast<double>( rand() ) / RAND_MAX;

        if ( roll < blockChance ) {
            double targetHealth = target.character().vitals().health();
            double effectiveDamage = ( std::min )( damage, targetHealth );

            Json::Value xpPayload;
            xpPayload[ "skill" ] = static_cast<int>( blockSkill );
            xpPayload[ "experience" ] = ( std::max )( 1.0, effectiveDamage );
            target.publishEvent( CharacterEventType::SKILL_EXPERIENCE_GAINED, xpPayload );

            return;
        }

        Json::Value xpPayload;
        xpPayload[ "skill" ] = static_cast<int>( blockSkill );
        xpPayload[ "experience" ] = ( 1.0 );
        target.publishEvent( CharacterEventType::SKILL_EXPERIENCE_GAINED, xpPayload );
    }

    Json::Value payload;
    payload[ "value" ] = -damage;
    target.publishEvent( CharacterEventType::VITAL_HEALTH_CHANGED, payload );
}

void CombatController::computeCharactersLoot( std::unordered_map<std::string, CharacterInstance*>& characters, std::vector<Domain::Creature*>& creatures ) {
    if ( characters.empty() ) {
        return;
    }

    for ( const auto& creature : creatures ) {

        for ( const auto& [ sessionId, receiverInstance ] : characters ) {

            for ( const auto& lootEntry : creature->loot() ) {

                double roll = static_cast<double>( rand() ) / RAND_MAX;

                if ( roll > lootEntry.chance() ) {
                    continue;
                }

                int amount = lootEntry.minAmount() + ( rand() % ( lootEntry.maxAmount() - lootEntry.minAmount() + 1 ) );

                if ( amount <= 0 ) {
                    continue;
                }

                Json::Value payload;
                payload[ "amount" ] = amount;

                if ( lootEntry.isCurrency() ) {
                    payload[ "type" ] = Domain::CurrencyHelper::typeToString( lootEntry.currency() );
                    receiverInstance->publishEvent( CharacterEventType::CURRENCY_GAINED, payload );

                } else {
                    payload[ "item" ] = lootEntry.id();
                    receiverInstance->publishEvent( CharacterEventType::ITEM_GAINED, payload );
                }
            }

            Json::Value payload;
            payload[ "creature" ] = creature->id();
            receiverInstance->publishEvent( CharacterEventType::CREATURE_KILLED, payload );
        }
    }
}

void CombatController::computeCharactersExperience( std::unordered_map<std::string, CharacterInstance*>& characters, std::vector<Domain::Creature*>& creatures ) {
    if ( characters.empty() ) {
        return;
    }

    double totalXP = 0.0;
    for ( const auto& creature : creatures ) {
        totalXP += creature->experience();
    }

    if ( totalXP <= 0.0 ) {
        return;
    }

    int xpPerCharacter = static_cast<int>( std::ceil( totalXP / characters.size() ) );

    for ( const auto& [ sessionId, characterInstance ] : characters ) {
        Json::Value payload;
        payload[ "value" ] = xpPerCharacter;
        characterInstance->publishEvent( CharacterEventType::PROGRESSION_EXPERIENCE_GAINED, payload );
    }
}

} // namespace Engine
