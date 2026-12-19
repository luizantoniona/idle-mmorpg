#ifndef HUBTREASURY_H
#define HUBTREASURY_H

#include <map>
#include <string>

namespace Domain {

class HubTreasury {
public:
    HubTreasury();

    const std::map<std::string, int>& balances() const;
    const std::map<std::string, long long>& received() const;
    const std::map<std::string, long long>& paid() const;

    int balance( const std::string& idCurrency ) const;
    bool canAfford( const std::string& idCurrency, int amount ) const;

    void restore( const std::string& idCurrency, int balance, long long received, long long paid );

    void seed( const std::string& idCurrency, int amount );
    void deposit( const std::string& idCurrency, int amount );
    bool withdraw( const std::string& idCurrency, int amount );

    bool changed() const;
    void markSaved();

private:
    std::map<std::string, int> _balances;
    std::map<std::string, long long> _received;
    std::map<std::string, long long> _paid;
    bool _changed;
};

} // namespace Domain

#endif // HUBTREASURY_H
