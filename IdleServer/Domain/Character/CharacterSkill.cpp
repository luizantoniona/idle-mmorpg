#include "CharacterSkill.h"

#include <Domain/Skill/SkillHelper.h>

namespace Domain {

CharacterSkill::CharacterSkill() :
    _nodeRanks(),
    _type( SkillType::UNKNOWN ),
    _level( 0 ),
    _bonusLevel( 0 ),
    _experience( 0 ),
    _skill( nullptr ) {
}

Json::Value CharacterSkill::toJson() {
    Json::Value values;
    values[ "type" ] = SkillHelper::typeToString( _type );
    values[ "level" ] = _level;
    values[ "bonusLevel" ] = _bonusLevel;
    values[ "experience" ] = _experience;
    values[ "experienceNextLevel" ] = skill()->experienceForNextLevel( level() );
    values[ "skill" ] = skill()->toJson();
    return values;
}

SkillType CharacterSkill::type() const {
    return _type;
}

void CharacterSkill::setType( SkillType type ) {
    _type = type;
}

int CharacterSkill::level() const {
    return _level;
}

void CharacterSkill::setLevel( int level ) {
    _level = level;
}

int CharacterSkill::bonusLevel() const {
    return _bonusLevel;
}

void CharacterSkill::setBonusLevel( int bonusLevel ) {
    _bonusLevel = bonusLevel;
}

void CharacterSkill::modifyBonusLevel( int modifier ) {
    _bonusLevel += modifier;
}

int CharacterSkill::experience() const {
    return _experience;
}

void CharacterSkill::setExperience( int experience ) {
    _experience = experience;
}

void CharacterSkill::clear() {
    _bonusLevel = 0;
}

Skill* CharacterSkill::skill() const {
    return _skill;
}

void CharacterSkill::setSkill( Skill* skill ) {
    _skill = skill;
}

const std::unordered_map<std::string, int>& CharacterSkill::nodeRanks() const {
    return _nodeRanks;
}

int CharacterSkill::nodeRank( const std::string& idNode ) const {
    auto it = _nodeRanks.find( idNode );

    return it != _nodeRanks.end() ? it->second : 0;
}

void CharacterSkill::setNodeRank( const std::string& idNode, int rank ) {
    _nodeRanks[ idNode ] = rank;
}

int CharacterSkill::spentPoints() const {
    if ( !_skill ) {
        return 0;
    }

    int spent = 0;

    for ( const auto& [ idNode, rank ] : _nodeRanks ) {
        const SkillNode* node = _skill->tree().nodeById( idNode );

        if ( node ) {
            spent += node->cost() * rank;
        }
    }

    return spent;
}

int CharacterSkill::availablePoints() const {
    return _level - spentPoints();
}

} // namespace Domain
