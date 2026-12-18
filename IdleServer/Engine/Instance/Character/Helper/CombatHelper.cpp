#include "CombatHelper.h"

namespace Engine {

double CombatHelper::attackSpeedByItem( const Domain::Item* item ) {
    if ( !item ) {
        return 1.0;
    }

    if ( item->attackSpeed() > 0.0 ) {
        return item->attackSpeed();
    }

    const Domain::ItemCategory* category = item->categoryDefinition();

    return category ? category->attackSpeed() : 0.0;
}

Domain::SkillType CombatHelper::skillTypeByItem( const Domain::Item* item ) {
    if ( !item ) {
        return Domain::SkillType::FIST_MASTERY;
    }

    const Domain::ItemCategory* category = item->categoryDefinition();

    return category ? category->skill() : Domain::SkillType::UNKNOWN;
}

bool CombatHelper::itemEnablesSkill( const Domain::Item* item, Domain::SkillType skill ) {
    const Domain::ItemCategory* category = item ? item->categoryDefinition() : nullptr;

    return category && skill != Domain::SkillType::UNKNOWN && category->skill() == skill;
}

bool CombatHelper::isSkillActive( Domain::Character& character, Domain::SkillType skill ) {
    const Domain::Item* weapon = character.equipment().weapon().item();

    return skillTypeByItem( weapon ) == skill || itemEnablesSkill( character.equipment().offhand().item(), skill );
}

double CombatHelper::skillTreeBonus( Domain::Character& character, Domain::SkillNodeEffectType effectType ) {
    double bonus = 0.0;

    for ( const auto& [ skillType, characterSkill ] : character.skills().skills() ) {
        const Domain::Skill* skill = characterSkill.skill();

        if ( !skill || !isSkillActive( character, skillType ) ) {
            continue;
        }

        for ( const auto& node : skill->tree().nodes() ) {
            if ( node.effectType() == effectType ) {
                bonus += node.valuePerRank() * characterSkill.nodeRank( node.id() );
            }
        }
    }

    return bonus;
}

bool CombatHelper::hasSpellNode( Domain::Character& character, const Domain::Spell& spell ) {
    const Domain::CharacterSkill* characterSkill = character.skills().skill( spell.skill() );
    const Domain::Skill* skill = characterSkill ? characterSkill->skill() : nullptr;

    if ( !skill ) {
        return false;
    }

    for ( const auto& node : skill->tree().nodes() ) {
        if ( node.effectType() == Domain::SkillNodeEffectType::SPELL && node.spell() == spell.id() ) {
            return characterSkill->nodeRank( node.id() ) > 0;
        }
    }

    return false;
}

} // namespace Engine
