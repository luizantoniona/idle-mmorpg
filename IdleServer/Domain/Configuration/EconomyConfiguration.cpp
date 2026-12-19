#include "EconomyConfiguration.h"

#include <algorithm>

namespace Domain {

EconomyConfiguration::EconomyConfiguration() :
    _currencies(),
    _treasuryInitial(),
    _appearanceEditCost(),
    _merchantMarkupPercent( 0 ) {
}

const std::vector<Currency>& EconomyConfiguration::currencies() const {
    return _currencies;
}

void EconomyConfiguration::addCurrency( const Currency& currency ) {
    _currencies.push_back( currency );
}

void EconomyConfiguration::addFirstCurrency( const Currency& currency ) {
    _currencies.insert( _currencies.begin(), currency );
}

const Currency* EconomyConfiguration::currencyByType( CurrencyTypeEnum type ) const {
    auto it = std::find_if( _currencies.begin(), _currencies.end(), [ & ]( const Currency& currency ) {
        return currency.type() == type;
    } );

    return it != _currencies.end() ? &( *it ) : nullptr;
}

const Currency& EconomyConfiguration::baseCurrency() const {
    return *currencyByType( CurrencyTypeEnum::BASE );
}

const HubCost& EconomyConfiguration::appearanceEditCost() const {
    return _appearanceEditCost;
}

void EconomyConfiguration::setAppearanceEditCost( const HubCost& appearanceEditCost ) {
    _appearanceEditCost = appearanceEditCost;
}

int EconomyConfiguration::merchantMarkupPercent() const {
    return _merchantMarkupPercent;
}

void EconomyConfiguration::setMerchantMarkupPercent( int merchantMarkupPercent ) {
    _merchantMarkupPercent = merchantMarkupPercent;
}

const std::vector<HubCost>& EconomyConfiguration::treasuryInitial() const {
    return _treasuryInitial;
}

void EconomyConfiguration::addTreasuryInitial( const HubCost& amount ) {
    _treasuryInitial.push_back( amount );
}

} // namespace Domain
