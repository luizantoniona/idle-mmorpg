#include "ItemCategory.h"

namespace Domain {

ItemCategory::ItemCategory() :
    _id( "" ),
    _attackSpeed( 0.0 ),
    _skill( SkillType::UNKNOWN ),
    _blocks( false ),
    _usable( false ) {
}

std::string ItemCategory::id() const {
    return _id;
}

void ItemCategory::setId( const std::string& id ) {
    _id = id;
}

SkillType ItemCategory::skill() const {
    return _skill;
}

void ItemCategory::setSkill( SkillType skill ) {
    _skill = skill;
}

double ItemCategory::attackSpeed() const {
    return _attackSpeed;
}

void ItemCategory::setAttackSpeed( double attackSpeed ) {
    _attackSpeed = attackSpeed;
}

bool ItemCategory::blocks() const {
    return _blocks;
}

void ItemCategory::setBlocks( bool blocks ) {
    _blocks = blocks;
}

bool ItemCategory::usable() const {
    return _usable;
}

void ItemCategory::setUsable( bool usable ) {
    _usable = usable;
}

} // namespace Domain
