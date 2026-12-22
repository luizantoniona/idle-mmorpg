#include "CharacterBelt.h"

namespace Domain {

CharacterBelt::CharacterBelt() :
    _items(),
    _cooldowns() {
}

int CharacterBelt::size() const {
    return static_cast<int>( _items.size() );
}

void CharacterBelt::resize( int size ) {
    _items.resize( size );
    _cooldowns.resize( size, 0 );
}

const std::string& CharacterBelt::item( int slot ) const {
    return _items[ slot ];
}

void CharacterBelt::setItem( int slot, const std::string& idItem ) {
    if ( slot >= size() ) {
        resize( slot + 1 );
    }

    _items[ slot ] = idItem;
}

void CharacterBelt::clearItem( const std::string& idItem ) {
    for ( std::string& slotItem : _items ) {
        if ( slotItem == idItem ) {
            slotItem.clear();
        }
    }
}

int CharacterBelt::cooldown( int slot ) const {
    return _cooldowns[ slot ];
}

void CharacterBelt::setCooldown( int slot, int ticks ) {
    _cooldowns[ slot ] = ticks;
}

bool CharacterBelt::isValidSlot( int slot ) const {
    return slot >= 0 && slot < size();
}

} // namespace Domain
