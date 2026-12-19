#ifndef ECONOMYCONFIGURATION_H
#define ECONOMYCONFIGURATION_H

#include <vector>

#include <Domain/Currency/Currency.h>
#include <Domain/World/HubCost.h>

namespace Domain {

class EconomyConfiguration {
public:
    EconomyConfiguration();

    const std::vector<Currency>& currencies() const;
    void addCurrency( const Currency& currency );
    void addFirstCurrency( const Currency& currency );
    const Currency* currencyByType( CurrencyTypeEnum type ) const;
    const Currency& baseCurrency() const;

    const HubCost& appearanceEditCost() const;
    void setAppearanceEditCost( const HubCost& appearanceEditCost );

    int merchantMarkupPercent() const;
    void setMerchantMarkupPercent( int merchantMarkupPercent );

    const std::vector<HubCost>& treasuryInitial() const;
    void addTreasuryInitial( const HubCost& amount );

private:
    std::vector<Currency> _currencies;
    std::vector<HubCost> _treasuryInitial;
    HubCost _appearanceEditCost;
    int _merchantMarkupPercent;
};

} // namespace Domain

#endif // ECONOMYCONFIGURATION_H
