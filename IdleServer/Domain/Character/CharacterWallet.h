#ifndef CHARACTERWALLET_H
#define CHARACTERWALLET_H

#include <map>
#include <string>

#include <json/json.h>

namespace Domain {

class CharacterWallet {
public:
    CharacterWallet();

    Json::Value toJson();

    const std::map<std::string, int>& balances() const;

    int balance( const std::string& idCurrency ) const;
    void setBalance( const std::string& idCurrency, int amount );

    bool canAfford( const std::string& idCurrency, int amount ) const;
    void deposit( const std::string& idCurrency, int amount );
    bool withdraw( const std::string& idCurrency, int amount );

private:
    std::map<std::string, int> _balances;
};

} // namespace Domain

#endif // CHARACTERWALLET_H
