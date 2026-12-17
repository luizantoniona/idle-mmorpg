#include "SkillNodeRequirement.h"

namespace Domain {

SkillNodeRequirement::SkillNodeRequirement() :
    _node( "" ),
    _rank( 1 ) {
}

std::string SkillNodeRequirement::node() const {
    return _node;
}

void SkillNodeRequirement::setNode( const std::string& node ) {
    _node = node;
}

int SkillNodeRequirement::rank() const {
    return _rank;
}

void SkillNodeRequirement::setRank( int rank ) {
    _rank = rank;
}

} // namespace Domain
