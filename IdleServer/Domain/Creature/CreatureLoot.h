#ifndef CREATURELOOT_H
#define CREATURELOOT_H

#include <string>

#include <Domain/Currency/CurrencyTypeEnum.h>

namespace Domain {

class CreatureLoot {
public:
    CreatureLoot();

    bool isCurrency() const;

    std::string id() const;
    void setId( const std::string& id );

    CurrencyTypeEnum currency() const;
    void setCurrency( CurrencyTypeEnum currency );

    double chance() const;
    void setChance( double chance );

    int minAmount() const;
    void setMinAmount( int minAmount );

    int maxAmount() const;
    void setMaxAmount( int maxAmount );

private:
    std::string _id;
    CurrencyTypeEnum _currency;
    double _chance;
    int _minAmount;
    int _maxAmount;
};

} // namespace Domain

#endif // CREATURELOOT_H
