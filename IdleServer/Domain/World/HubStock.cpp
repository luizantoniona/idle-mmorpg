#include "HubStock.h"

#include <algorithm>
#include <limits>

namespace Domain {

HubStock::HubStock() :
    _items(),
    _changed( false ) {
}

const std::map<std::string, int>& HubStock::items() const {
    return _items;
}

int HubStock::amount( const std::string& idItem ) const {
    auto iterator = _items.find( idItem );

    return iterator != _items.end() ? iterator->second : 0;
}

void HubStock::restore( const std::string& idItem, int amount ) {
    _items[ idItem ] = ( std::max )( 0, amount );
}

void HubStock::add( const std::string& idItem, int amount ) {
    if ( amount <= 0 ) {
        return;
    }

    const long long total = static_cast<long long>( this->amount( idItem ) ) + amount;

    _items[ idItem ] = static_cast<int>( ( std::min )( total, static_cast<long long>( ( std::numeric_limits<int>::max )() ) ) );
    _changed = true;
}

bool HubStock::remove( const std::string& idItem, int amount ) {
    if ( amount <= 0 || this->amount( idItem ) < amount ) {
        return false;
    }

    _items[ idItem ] -= amount;
    _changed = true;

    return true;
}

bool HubStock::changed() const {
    return _changed;
}

void HubStock::markSaved() {
    _changed = false;
}

} // namespace Domain
