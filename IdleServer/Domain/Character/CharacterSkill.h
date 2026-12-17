#ifndef CHARACTERSKILL_H
#define CHARACTERSKILL_H

#include <string>
#include <unordered_map>

#include <json/json.h>

#include <Domain/Skill/Skill.h>
#include <Domain/Skill/SkillType.h>

namespace Domain {

class CharacterSkill {
public:
    CharacterSkill();

    Json::Value toJson();

    SkillType type() const;
    void setType( SkillType type );

    int level() const;
    void setLevel( int level );

    int bonusLevel() const;
    void setBonusLevel( int bonusLevel );
    void modifyBonusLevel( int modifier );

    int experience() const;
    void setExperience( int experience );

    void clear();

    Skill* skill() const;
    void setSkill( Skill* skill );

    const std::unordered_map<std::string, int>& nodeRanks() const;
    int nodeRank( const std::string& idNode ) const;
    void setNodeRank( const std::string& idNode, int rank );

    int spentPoints() const;
    int availablePoints() const;

private:
    std::unordered_map<std::string, int> _nodeRanks;
    SkillType _type;
    int _level;
    int _bonusLevel;
    int _experience;
    Skill* _skill;
};

} // namespace Domain

#endif // CHARACTERSKILL_H
