#include "Action.h"

namespace Domain {

Action::Action() :
    _type( ActionType::UNKNOWN ) {
}

ActionType Action::type() const {
    return _type;
}

void Action::setType( ActionType type ) {
    _type = type;
}

std::string Action::description() const {
    return _description;
}

void Action::setDescription( const std::string& description ) {
    _description = description;
}

std::string Action::art() const {
    return _art;
}

void Action::setArt( const std::string& art ) {
    _art = art;
}

const std::vector<ActionOption>& Action::options() const {
    return _options;
}

void Action::addOption( const ActionOption& option ) {
    _options.push_back( option );
}

} // namespace Domain
