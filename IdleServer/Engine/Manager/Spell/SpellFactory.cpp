#include "SpellFactory.h"

#include <iostream>

#include <Engine/Manager/Server/ServerImageManager.h>
#include <Shared/Commons/Singleton.h>

namespace Manager {

std::unique_ptr<Domain::Spell> SpellFactory::createSpell( const Json::Value& spellJson, Domain::SkillType mastery, const std::string& baseDir ) {
    std::cout << "SpellFactory::createSpell Spell: " << spellJson[ "id" ].asString() << std::endl;

    if ( spellJson[ "id" ].asString().empty() ) {
        std::cerr << "SpellFactory::createSpell [INVALID SPELL] a spell without id in " << baseDir << std::endl;
        return nullptr;
    }

    auto spell = std::make_unique<Domain::Spell>();

    spell->setSkill( mastery );
    spell->setId( spellJson[ "id" ].asString() );
    spell->setName( spellJson[ "name" ].asString() );
    spell->setDescription( spellJson[ "description" ].asString() );
    spell->setType( spellJson[ "type" ].asString() );

    spell->setIcon( spellJson[ "icon" ].asString() );
    Commons::Singleton<Manager::ServerImageManager>::instance().loadImage( spell->icon(), baseDir + spell->icon() );

    spell->setManaCost( spellJson[ "manaCost" ].asInt() );
    spell->setCooldown( spellJson[ "cooldown" ].asInt() );
    spell->effect().setType( spellJson[ "effect" ][ "type" ].asString() );
    spell->effect().setValue( spellJson[ "effect" ][ "value" ].asDouble() );

    return spell;
}

} // namespace Manager
