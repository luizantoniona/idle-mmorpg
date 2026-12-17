#include "ActionOption.h"

namespace Domain {

ActionOption::ActionOption() :
    _itemId( "" ),
    _description( "" ),
    _duration( 0.0 ),
    _stage( 0 ),
    _experience( 0 ) {
}

int ActionOption::stage() const {
    return _stage;
}

void ActionOption::setStage( int stage ) {
    _stage = stage;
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
