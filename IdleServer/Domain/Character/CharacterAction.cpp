#include "CharacterAction.h"

namespace Domain {

CharacterAction::CharacterAction() :
    _description( "" ),
    _art( "" ),
    _selectedOption(),
    _options(),
    _type( ActionType::UNKNOWN ),
    _skillLevel( 0 ) {
}

Json::Value CharacterAction::toJson() const {
    Json::Value values;
    values[ "type" ] = static_cast<int>( _type );
    values[ "description" ] = _description;
    values[ "skillLevel" ] = _skillLevel;

    if ( !_art.empty() ) {
        values[ "art" ] = _art;
    }

    if ( !_options.empty() ) {
        Json::Value optionsJson;

        for ( const auto& option : _options ) {
            optionsJson.append( optionToJson( option ) );
        }
        values[ "options" ] = optionsJson;
    }

    if ( _selectedOption.duration() > 0 ) {
        values[ "selectedOption" ] = optionToJson( _selectedOption );
    }

    return values;
}

Json::Value CharacterAction::optionToJson( const CharacterActionOption& option ) {
    Json::Value optionJson;
    optionJson[ "id" ] = option.id();
    optionJson[ "minSkillLevel" ] = option.minSkillLevel();
    optionJson[ "duration" ] = option.duration();
    optionJson[ "experience" ] = option.experience();
    optionJson[ "description" ] = option.description();

    if ( !option.itemId().empty() ) {
        Json::Value itemJson;
        itemJson[ "id" ] = option.itemId();
        itemJson[ "name" ] = option.itemName();
        itemJson[ "icon" ] = option.itemIcon();

        optionJson[ "item" ] = itemJson;
    }

    return optionJson;
}

ActionType CharacterAction::type() const {
    return _type;
}

void CharacterAction::setType( ActionType type ) {
    _type = type;
}

std::string CharacterAction::description() const {
    return _description;
}

void CharacterAction::setDescription( const std::string& description ) {
    _description = description;
}

std::string CharacterAction::art() const {
    return _art;
}

void CharacterAction::setArt( const std::string& art ) {
    _art = art;
}

int CharacterAction::skillLevel() const {
    return _skillLevel;
}

void CharacterAction::setSkillLevel( int skillLevel ) {
    _skillLevel = skillLevel;
}

CharacterActionOption CharacterAction::selectedOption() const {
    return _selectedOption;
}

void CharacterAction::setSelectedOption( const CharacterActionOption& selectedOption ) {
    _selectedOption = selectedOption;
}

std::vector<CharacterActionOption> CharacterAction::options() const {
    return _options;
}

void CharacterAction::setOptions( const std::vector<CharacterActionOption>& options ) {
    _options = options;
}

} // namespace Domain
