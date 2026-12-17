#include "CombatHelper.h"

namespace Engine {

double CombatHelper::attackSpeedByItem( const Domain::Item* item ) {
    if ( !item ) {
        return 1.0;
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

} // namespace Engine
