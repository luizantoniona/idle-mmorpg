#ifndef SKILLHELPER_H
#define SKILLHELPER_H

#include <string>

#include "SkillMilestoneType.h"
#include "SkillNodeEffectType.h"
#include "SkillType.h"

namespace Domain {

class SkillHelper {
public:
    static SkillType stringToType( const std::string& type );
    static std::string typeToString( SkillType type );

    static SkillMilestoneType stringToMilestoneType( const std::string& type );
    static std::string milestoneTypeToString( SkillMilestoneType type );

    static SkillNodeEffectType stringToNodeEffectType( const std::string& type );
    static std::string nodeEffectTypeToString( SkillNodeEffectType type );
};

} // namespace Domain

#endif // SKILLHELPER_H
