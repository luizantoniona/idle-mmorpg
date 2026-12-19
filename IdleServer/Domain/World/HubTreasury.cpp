#include "HubTreasury.h"

#include <algorithm>
#include <limits>

namespace Domain {

HubTreasury::HubTreasury() :
    _balances(),
    _received(),
    _paid(),
    _changed( false ) {
}

const std::map<std::string, int>& HubTreasury::balances() const {
    return _balances;
}

const std::map<std::string, long long>& HubTreasury::received() const {
    return _received;
}

const std::map<std::string, long long>& HubTreasury::paid() const {
    return _paid;
}

int HubTreasury::balance( const std::string& idCurrency ) const {
    auto iterator = _balances.find( idCurrency );

    return iterator != _balances.end() ? iterator->second : 0;
}

bool HubTreasury::canAfford( const std::string& idCurrency, int amount ) const {
    return balance( idCurrency ) >= amount;
}

void HubTreasury::restore( const std::string& idCurrency, int balance, long long received, long long paid ) {
    _balances[ idCurrency ] = ( std::max )( 0, balance );
    _received[ idCurrency ] = ( std::max )( 0LL, received );
    _paid[ idCurrency ] = ( std::max )( 0LL, paid );
}

void HubTreasury::seed( const std::string& idCurrency, int amount ) {
    _balances[ idCurrency ] = ( std::max )( 0, amount );
    _received[ idCurrency ] = 0;
    _paid[ idCurrency ] = 0;
    _changed = true;
}

void HubTreasury::deposit( const std::string& idCurrency, int amount ) {
    if ( amount <= 0 ) {
        return;
    }

    const long long total = static_cast<long long>( balance( idCurrency ) ) + amount;

    _balances[ idCurrency ] = static_cast<int>( ( std::min )( total, static_cast<long long>( ( std::numeric_limits<int>::max )() ) ) );
    _received[ idCurrency ] += amount;
    _changed = true;
}

bool HubTreasury::withdraw( const std::string& idCurrency, int amount ) {
    if ( amount <= 0 || !canAfford( idCurrency, amount ) ) {
        return false;
    }

    _balances[ idCurrency ] -= amount;
    _paid[ idCurrency ] += amount;
    _changed = true;

    return true;
}

bool HubTreasury::changed() const {
    return _changed;
}

void HubTreasury::markSaved() {
    _changed = false;
}

} // namespace Domain
