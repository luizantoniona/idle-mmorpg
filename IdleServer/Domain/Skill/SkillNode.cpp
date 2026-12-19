#include "SkillNode.h"

#include "SkillHelper.h"

namespace Domain {

SkillNode::SkillNode() :
    _id( "" ),
    _branch( "" ),
    _name( "" ),
    _description( "" ),
    _spell( "" ),
    _requirements(),
    _valuePerRank( 0.0 ),
    _effectType( SkillNodeEffectType::UNKNOWN ),
    _minSkillLevel( 0 ),
    _maxRank( 1 ),
    _cost( 1 ) {
}

Json::Value SkillNode::toJson() const {
    Json::Value values;
    values[ "id" ] = _id;
    values[ "branch" ] = _branch;
    values[ "name" ] = _name;
    values[ "description" ] = _description;
    values[ "effect" ] = SkillHelper::nodeEffectTypeToString( _effectType );
    values[ "minSkillLevel" ] = _minSkillLevel;
    values[ "maxRank" ] = _maxRank;
    values[ "cost" ] = _cost;

    Json::Value requirementsJson( Json::arrayValue );

    for ( const auto& requirement : _requirements ) {
        Json::Value requirementJson;
        requirementJson[ "node" ] = requirement.node();
        requirementJson[ "rank" ] = requirement.rank();
        requirementsJson.append( requirementJson );
    }

    values[ "requires" ] = requirementsJson;

    if ( _effectType == SkillNodeEffectType::SPELL ) {
        values[ "spell" ] = _spell;

    } else {
        values[ "valuePerRank" ] = _valuePerRank;
    }

    return values;
}

std::string SkillNode::id() const {
    return _id;
}

void SkillNode::setId( const std::string& id ) {
    _id = id;
}

std::string SkillNode::branch() const {
    return _branch;
}

void SkillNode::setBranch( const std::string& branch ) {
    _branch = branch;
}

std::string SkillNode::name() const {
    return _name;
}

void SkillNode::setName( const std::string& name ) {
    _name = name;
}

std::string SkillNode::description() const {
    return _description;
}

void SkillNode::setDescription( const std::string& description ) {
    _description = description;
}

const std::vector<SkillNodeRequirement>& SkillNode::requirements() const {
    return _requirements;
}

void SkillNode::addRequirement( const SkillNodeRequirement& requirement ) {
    _requirements.push_back( requirement );
}

SkillNodeEffectType SkillNode::effectType() const {
    return _effectType;
}

void SkillNode::setEffectType( SkillNodeEffectType effectType ) {
    _effectType = effectType;
}

std::string SkillNode::spell() const {
    return _spell;
}

void SkillNode::setSpell( const std::string& spell ) {
    _spell = spell;
}

double SkillNode::valuePerRank() const {
    return _valuePerRank;
}

void SkillNode::setValuePerRank( double valuePerRank ) {
    _valuePerRank = valuePerRank;
}

int SkillNode::minSkillLevel() const {
    return _minSkillLevel;
}

void SkillNode::setMinSkillLevel( int minSkillLevel ) {
    _minSkillLevel = minSkillLevel;
}

int SkillNode::maxRank() const {
    return _maxRank;
}

void SkillNode::setMaxRank( int maxRank ) {
    _maxRank = maxRank;
}

int SkillNode::cost() const {
    return _cost;
}

void SkillNode::setCost( int cost ) {
    _cost = cost;
}

} // namespace Domain
