#ifndef SKILLNODE_H
#define SKILLNODE_H

#include <string>
#include <vector>

#include <json/json.h>

#include "SkillNodeEffectType.h"
#include "SkillNodeRequirement.h"

namespace Domain {

class SkillNode {
public:
    SkillNode();

    Json::Value toJson() const;

    std::string id() const;
    void setId( const std::string& id );

    std::string branch() const;
    void setBranch( const std::string& branch );

    std::string name() const;
    void setName( const std::string& name );

    std::string description() const;
    void setDescription( const std::string& description );

    const std::vector<SkillNodeRequirement>& requirements() const;
    void addRequirement( const SkillNodeRequirement& requirement );

    SkillNodeEffectType effectType() const;
    void setEffectType( SkillNodeEffectType effectType );

    std::string spell() const;
    void setSpell( const std::string& spell );

    double valuePerRank() const;
    void setValuePerRank( double valuePerRank );

    int minSkillLevel() const;
    void setMinSkillLevel( int minSkillLevel );

    int maxRank() const;
    void setMaxRank( int maxRank );

    int cost() const;
    void setCost( int cost );

private:
    std::string _id;
    std::string _branch;
    std::string _name;
    std::string _description;
    std::string _spell;
    std::vector<SkillNodeRequirement> _requirements;
    double _valuePerRank;
    SkillNodeEffectType _effectType;
    int _minSkillLevel;
    int _maxRank;
    int _cost;
};

} // namespace Domain

#endif // SKILLNODE_H
