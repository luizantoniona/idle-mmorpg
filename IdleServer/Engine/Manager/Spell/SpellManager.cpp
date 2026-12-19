#include "SpellManager.h"

namespace Manager {

SpellManager::SpellManager() :
    _spells() {
}

void SpellManager::initialize( std::unordered_map<std::string, std::unique_ptr<Domain::Spell>> spells ) {
    _spells = std::move( spells );
}

Domain::Spell* SpellManager::spellById( const std::string& spellId ) {
    auto it = _spells.find( spellId );
    if ( it != _spells.end() ) {
        return it->second.get();
    }

    return nullptr;
}

const std::unordered_map<std::string, std::unique_ptr<Domain::Spell>>& SpellManager::spells() const {
    return _spells;
}

} // namespace Manager
