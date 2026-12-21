#ifndef CHARACTERACTION_H
#define CHARACTERACTION_H

#include <json/json.h>

#include <string>

#include <Domain/Action/ActionType.h>

#include "CharacterActionOption.h"

namespace Domain {

class CharacterAction {
public:
    CharacterAction();

    Json::Value toJson() const;

    ActionType type() const;
    void setType( ActionType type );

    std::string description() const;
    void setDescription( const std::string& description );

    std::string art() const;
    void setArt( const std::string& art );

    int skillLevel() const;
    void setSkillLevel( int skillLevel );

    CharacterActionOption selectedOption() const;
    void setSelectedOption( const CharacterActionOption& selectedOption );

    std::vector<CharacterActionOption> options() const;
    void setOptions( const std::vector<CharacterActionOption>& options );

private:
    static Json::Value optionToJson( const CharacterActionOption& option );

    std::string _description;
    std::string _art;
    CharacterActionOption _selectedOption;
    std::vector<CharacterActionOption> _options;
    ActionType _type;
    int _skillLevel;
};

} // namespace Domain

#endif // CHARACTERACTION_H
