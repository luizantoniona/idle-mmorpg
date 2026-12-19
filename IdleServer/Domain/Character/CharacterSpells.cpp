#include "CharacterSpells.h"

namespace Domain {

CharacterSpells::CharacterSpells() {
}

Json::Value CharacterSpells::toJson() {
    Json::Value values( Json::arrayValue );
    for ( const auto& spell : _spells ) {
        values.append( spell.toJson() );
    }

    Json::Value spells;
    spells[ "spells" ] = values;
    return spells;
}

std::vector<CharacterSpell>& CharacterSpells::spells() {
    return _spells;
}

CharacterSpell* CharacterSpells::spellById( const std::string& id ) {
    for ( auto& spell : _spells ) {
        if ( spell.id() == id ) {
            return &spell;
        }
    }

    return nullptr;
}

void CharacterSpells::setSpells( const std::vector<CharacterSpell>& spells ) {
    _spells = spells;
}

void CharacterSpells::addSpell( const CharacterSpell& spell ) {
    _spells.push_back( spell );
}

} // namespace Domain
