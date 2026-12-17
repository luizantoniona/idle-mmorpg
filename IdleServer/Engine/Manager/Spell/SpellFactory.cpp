#include "SpellFactory.h"

#include <iostream>

#include <Domain/Skill/SkillHelper.h>
#include <Engine/Manager/Server/ServerImageManager.h>
#include <Shared/Commons/Singleton.h>
#include <Shared/Helper/JsonHelper.h>

namespace Manager {

std::unordered_map<std::string, std::unique_ptr<Domain::Spell>> SpellFactory::createSpells( const std::string& spellsPath ) {
    std::cout << "SpellFactory::createSpells" << std::endl;

    std::unordered_map<std::string, std::unique_ptr<Domain::Spell>> spells;

    Json::Value spellsConfig = Helper::JsonHelper::loadJsonFile( spellsPath + "spells.json" );

    for ( const auto& spellEntry : spellsConfig[ "spells" ] ) {
        std::string spellFilePath = spellsPath + spellEntry.asString() + ".json";

        auto spell = createSpell( spellFilePath );
        if ( spell ) {
            spells[ spell->id() ] = std::move( spell );

        } else {
            std::cerr << "Failed to load spell: " << spellFilePath << std::endl;
        }
    }

    std::cout << "SpellFactory::createSpells Number of spells loaded: " << spells.size() << std::endl;

    return spells;
}

std::unique_ptr<Domain::Spell> SpellFactory::createSpell( const std::string& spellPath ) {
    std::cout << "SpellFactory::createSpell Spell: " << spellPath << std::endl;

    Json::Value spellJson = Helper::JsonHelper::loadJsonFile( spellPath );

    const Domain::SkillType skill = Domain::SkillHelper::stringToType( spellJson[ "skill" ].asString() );

    if ( skill == Domain::SkillType::UNKNOWN || spellJson[ "minSkillLevel" ].asInt() < 0 ) {
        std::cerr << "SpellFactory::createSpell [INVALID SKILL LINK] " << spellPath << " (needs a known skill and a minSkillLevel of 0 or more)" << std::endl;
        return nullptr;
    }

    auto spell = std::make_unique<Domain::Spell>();

    spell->setSkill( skill );
    spell->setMinSkillLevel( spellJson[ "minSkillLevel" ].asInt() );
    spell->setId( spellJson[ "id" ].asString() );
    spell->setName( spellJson[ "name" ].asString() );
    spell->setDescription( spellJson[ "description" ].asString() );
    spell->setType( spellJson[ "type" ].asString() );

    spell->setIcon( spellJson[ "icon" ].asString() );
    std::string baseDir = spellPath.substr( 0, spellPath.find_last_of( '/' ) + 1 );
    Commons::Singleton<Manager::ServerImageManager>::instance().loadImage( spell->icon(), baseDir + spell->icon() );

    spell->setManaCost( spellJson[ "manaCost" ].asInt() );
    spell->setCooldown( spellJson[ "cooldown" ].asInt() );
    spell->effect().setType( spellJson[ "effect" ][ "type" ].asString() );
    spell->effect().setValue( spellJson[ "effect" ][ "value" ].asDouble() );

    return spell;
}

} // namespace Manager
