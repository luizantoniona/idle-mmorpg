#include "ActionOption.h"

namespace Domain {

ActionOption::ActionOption() :
    _id( "" ),
    _itemId( "" ),
    _description( "" ),
    _duration( 0.0 ),
    _minSkillLevel( 0 ),
    _experience( 0 ) {
}

const std::string& ActionOption::id() const {
    return _id;
}

void ActionOption::setId( const std::string& id ) {
    _id = id;
}

int ActionOption::minSkillLevel() const {
    return _minSkillLevel;
}

void ActionOption::setMinSkillLevel( int minSkillLevel ) {
    _minSkillLevel = minSkillLevel;
}

double ActionOption::duration() const {
    return _duration;
}

void ActionOption::setDuration( double duration ) {
    _duration = duration;
}

int ActionOption::experience() const {
    return _experience;
}

void ActionOption::setExperience( int experience ) {
    _experience = experience;
}

const std::string& ActionOption::itemId() const {
    return _itemId;
}

void ActionOption::setItemId( const std::string& id ) {
    _itemId = id;
}

std::string ActionOption::description() const {
    return _description;
}

void ActionOption::setDescription( const std::string& description ) {
    _description = description;
}

} // namespace Domain
