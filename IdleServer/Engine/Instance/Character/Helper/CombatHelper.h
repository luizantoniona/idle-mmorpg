#ifndef COMBATHELPER_H
#define COMBATHELPER_H

#include <Domain/Character/Character.h>
#include <Domain/Item/Item.h>
#include <Domain/Skill/SkillNodeEffectType.h>
#include <Domain/Skill/SkillType.h>
#include <Domain/Spell/Spell.h>

namespace Engine {

class CombatHelper {
public:
    static double attackSpeedByItem( const Domain::Item* item );

    static Domain::SkillType skillTypeByItem( const Domain::Item* item );

    static bool itemEnablesSkill( const Domain::Item* item, Domain::SkillType skill );

    static bool isSkillActive( Domain::Character& character, Domain::SkillType skill );

    static double skillTreeBonus( Domain::Character& character, Domain::SkillNodeEffectType effectType );

    static bool hasSpellNode( Domain::Character& character, const Domain::Spell& spell );
};

} // namespace Engine

#endif // COMBATHELPER_H
