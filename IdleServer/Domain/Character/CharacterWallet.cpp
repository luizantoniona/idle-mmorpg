#include "CharacterWallet.h"

#include <algorithm>
#include <limits>

namespace Domain {

CharacterWallet::CharacterWallet() :
    _balances() {
}

Json::Value CharacterWallet::toJson() {
    Json::Value values( Json::objectValue );

    for ( const auto& [ idCurrency, amount ] : _balances ) {
        values[ idCurrency ] = amount;
    }

    Json::Value wallet;
    wallet[ "wallet" ] = values;
    return wallet;
}

const std::map<std::string, int>& CharacterWallet::balances() const {
    return _balances;
}

int CharacterWallet::balance( const std::string& idCurrency ) const {
    auto iterator = _balances.find( idCurrency );

    return iterator != _balances.end() ? iterator->second : 0;
}

void CharacterWallet::setBalance( const std::string& idCurrency, int amount ) {
    _balances[ idCurrency ] = ( std::max )( 0, amount );
}

bool CharacterWallet::canAfford( const std::string& idCurrency, int amount ) const {
    return balance( idCurrency ) >= amount;
}

void CharacterWallet::deposit( const std::string& idCurrency, int amount ) {
    const long long total = static_cast<long long>( balance( idCurrency ) ) + amount;

    setBalance( idCurrency, static_cast<int>( ( std::min )( total, static_cast<long long>( ( std::numeric_limits<int>::max )() ) ) ) );
}

bool CharacterWallet::withdraw( const std::string& idCurrency, int amount ) {
    if ( !canAfford( idCurrency, amount ) ) {
        return false;
    }

    setBalance( idCurrency, balance( idCurrency ) - amount );

    return true;
}

} // namespace Domain
