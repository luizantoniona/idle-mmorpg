#include "SkillManager.h"

#include <iostream>
#include <unordered_set>

#include <Domain/Skill/SkillHelper.h>

#include "SkillFactory.h"

namespace Manager {

SkillManager::SkillManager() :
    _skills() {
}

void SkillManager::initialize( const std::string& skillsPath ) {
    _skills = Manager::SkillFactory::createSkills( skillsPath );
}

void SkillManager::validateTrees( const SpellManager& spellManager ) const {
    std::unordered_set<std::string> spellsInTrees;

    for ( const auto& [ skillType, skill ] : _skills ) {
        for ( const auto& node : skill->tree().nodes() ) {
            if ( node.effectType() != Domain::SkillNodeEffectType::SPELL ) {
                continue;
            }

            const auto spellIterator = spellManager.spells().find( node.spell() );

            if ( spellIterator == spellManager.spells().end() ) {
                std::cerr << "SkillManager::validateTrees [UNKNOWN SPELL] '" << node.spell() << "' in node " << node.id() << " of skill " << Domain::SkillHelper::typeToString( skillType ) << std::endl;
                continue;
            }

            if ( spellIterator->second->skill() != skillType ) {
                std::cerr << "SkillManager::validateTrees [SPELL OF ANOTHER SKILL] '" << node.spell() << "' in node " << node.id() << " of skill " << Domain::SkillHelper::typeToString( skillType ) << std::endl;
            }

            spellsInTrees.insert( node.spell() );
        }
    }

    for ( const auto& [ idSpell, spell ] : spellManager.spells() ) {
        if ( spellsInTrees.find( idSpell ) == spellsInTrees.end() ) {
            std::cerr << "SkillManager::validateTrees [SPELL WITHOUT NODE] " << idSpell << " is in no skill tree" << std::endl;
        }
    }
}

Domain::Skill* SkillManager::skill( Domain::SkillType skillType ) const {
    auto it = _skills.find( skillType );

    if ( it != _skills.end() ) {
        return it->second.get();
    }

    return nullptr;
}

const std::unordered_map<Domain::SkillType, std::unique_ptr<Domain::Skill>>& SkillManager::skills() const {
    return _skills;
}

} // namespace Manager
