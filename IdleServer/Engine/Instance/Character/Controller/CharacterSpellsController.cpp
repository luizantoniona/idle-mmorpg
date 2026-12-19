#include "CharacterSpellsController.h"

#include <cmath>

#include <Engine/Manager/Server/ServerConfigurationManager.h>
#include <Shared/Commons/Singleton.h>

namespace Engine {

CharacterSpellsController::CharacterSpellsController( CharacterEventBus& eventBus, CharacterMessageSender& messageSender,
                                                      Domain::Character& character,
                                                      Manager::SpellManager& spellManager ) :
    CharacterController( eventBus, messageSender ),
    _characterSpells( character.spells() ),
    _spellManager( spellManager ) {

    _eventBus.subscribe( CharacterEventType::SKILL_NODE_BOUGHT, [ this ]( const CharacterEvent& event ) {
        onSkillNodeBought( event );
    } );
}

void CharacterSpellsController::onEnterWorld() {
    const int tickRate = Commons::Singleton<Manager::ServerConfigurationManager>::instance().server().tickRate();

    for ( auto& spell : _characterSpells.spells() ) {
        resolveSpell( spell, tickRate );
    }

    _messageSender.sendMessage( MessageSenderType::CHARACTER_SPELLS, _characterSpells.toJson() );
}

void CharacterSpellsController::onLeaveWorld() {
}

void CharacterSpellsController::resolveSpell( Domain::CharacterSpell& characterSpell, int tickRate ) {
    Domain::Spell* resolved = _spellManager.spellById( characterSpell.id() );

    if ( !resolved ) {
        return;
    }

    characterSpell.setSpell( resolved );
    characterSpell.setCooldownTicks( static_cast<int>( std::lround( resolved->cooldown() * tickRate ) ) );
    characterSpell.setCount( characterSpell.cooldownTicks() );
}

void CharacterSpellsController::onSkillNodeBought( const CharacterEvent& event ) {
    const Json::Value& payload = event.payload();

    if ( !payload.isMember( "spell" ) || _characterSpells.spellById( payload[ "spell" ].asString() ) ) {
        return;
    }

    Domain::CharacterSpell characterSpell;
    characterSpell.setId( payload[ "spell" ].asString() );
    resolveSpell( characterSpell, Commons::Singleton<Manager::ServerConfigurationManager>::instance().server().tickRate() );

    if ( !characterSpell.spell() ) {
        return;
    }

    _characterSpells.addSpell( characterSpell );
    _messageSender.sendMessage( MessageSenderType::CHARACTER_SPELLS, _characterSpells.toJson() );
}

void CharacterSpellsController::onTick() {
    bool cooling = false;

    for ( auto& spell : _characterSpells.spells() ) {
        if ( !spell.spell() || spell.isReady() ) {
            continue;
        }

        spell.setCount( spell.count() + 1 );
        cooling = true;
    }

    if ( cooling ) {
        _messageSender.sendMessage( MessageSenderType::CHARACTER_SPELLS, _characterSpells.toJson() );
    }
}

} // namespace Engine
