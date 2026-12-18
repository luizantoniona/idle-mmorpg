#ifndef SPELLFACTORY_H
#define SPELLFACTORY_H

#include <memory>
#include <string>

#include <json/json.h>

#include <Domain/Skill/SkillType.h>
#include <Domain/Spell/Spell.h>

namespace Manager {

class SpellFactory {
public:
    static std::unique_ptr<Domain::Spell> createSpell( const Json::Value& spellJson, Domain::SkillType mastery, const std::string& baseDir );
};

} // namespace Manager

#endif // SPELLFACTORY_H
