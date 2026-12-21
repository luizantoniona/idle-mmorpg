#include "CharacterActionOption.h"

namespace Domain {

CharacterActionOption::CharacterActionOption() :
    _id( "" ),
    _itemId( "" ),
    _itemName( "" ),
    _itemIcon( "" ),
    _description( "" ),
    _duration( 0.0 ),
    _minSkillLevel( 0 ),
    _experience( 0 ) {
}

const std::string& CharacterActionOption::id() const {
    return _id;
}

void CharacterActionOption::setId( const std::string& id ) {
    _id = id;
}

int CharacterActionOption::minSkillLevel() const {
    return _minSkillLevel;
}

void CharacterActionOption::setMinSkillLevel( int minSkillLevel ) {
    _minSkillLevel = minSkillLevel;
}

double CharacterActionOption::duration() const {
    return _duration;
}

void CharacterActionOption::setDuration( double duration ) {
    _duration = duration;
}

int CharacterActionOption::experience() const {
    return _experience;
}

void CharacterActionOption::setExperience( int experience ) {
    _experience = experience;
}

const std::string& CharacterActionOption::itemId() const {
    return _itemId;
}

void CharacterActionOption::setItemId( const std::string& id ) {
    _itemId = id;
}

const std::string& CharacterActionOption::itemName() const {
    return _itemName;
}

void CharacterActionOption::setItemName( const std::string& name ) {
    _itemName = name;
}

const std::string& CharacterActionOption::itemIcon() const {
    return _itemIcon;
}

void CharacterActionOption::setItemIcon( const std::string& icon ) {
    _itemIcon = icon;
}

std::string CharacterActionOption::description() const {
    return _description;
}

void CharacterActionOption::setDescription( const std::string& description ) {
    _description = description;
}

} // namespace Domain
