#ifndef SKILLFACTORY_H
#define SKILLFACTORY_H

#include <memory>
#include <string>
#include <unordered_map>

#include <Domain/Skill/Skill.h>

namespace Manager {

class SkillFactory {
public:
    static std::unordered_map<Domain::SkillType, std::unique_ptr<Domain::Skill>> createSkills( const std::string& skillsPath );

    static std::unique_ptr<Domain::Skill> createSkill( const Json::Value& skillJson, const std::string& source );

private:
    static Domain::SkillTree createTree( const Json::Value& treeJson, const std::string& skillId );
    static bool createNode( const Json::Value& nodeJson, const Domain::SkillTree& tree, const std::string& skillId, Domain::SkillNode& node );
};

} // namespace Manager

#endif // SKILLFACTORY_H
