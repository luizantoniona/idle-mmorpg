#include "SkillBranch.h"

namespace Domain {

SkillBranch::SkillBranch() :
    _id( "" ),
    _name( "" ) {
}

std::string SkillBranch::id() const {
    return _id;
}

void SkillBranch::setId( const std::string& id ) {
    _id = id;
}

std::string SkillBranch::name() const {
    return _name;
}

void SkillBranch::setName( const std::string& name ) {
    _name = name;
}

} // namespace Domain
