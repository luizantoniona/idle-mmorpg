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
}

void CharacterSpellsController::onEnterWorld() {
    const int tickRate = Commons::Singleton<Manager::ServerConfigurationManager>::instance().tickRate();

    for ( auto& spell : _characterSpells.spells() ) {
        Domain::Spell* resolved = _spellManager.spellById( spell.id() );
        if ( !resolved ) {
            continue;
        }

        spell.setSpell( resolved );
        spell.setCooldownTicks( static_cast<int>( std::lround( resolved->cooldown() * tickRate ) ) );
        spell.setCount( spell.cooldownTicks() );
    }

    _messageSender.sendMessage( MessageSenderType::CHARACTER_SPELLS, _characterSpells.toJson() );
}

void CharacterSpellsController::onLeaveWorld() {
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
