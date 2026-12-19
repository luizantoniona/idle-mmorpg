#ifndef CURRENCY_H
#define CURRENCY_H

#include <string>

#include <json/json.h>

#include "CurrencyTypeEnum.h"

namespace Domain {

class Currency {
public:
    Currency();

    Json::Value toJson() const;

    std::string name() const;
    void setName( const std::string& name );

    std::string symbol() const;
    void setSymbol( const std::string& symbol );

    std::string icon() const;
    void setIcon( const std::string& icon );

    CurrencyTypeEnum type() const;
    void setType( CurrencyTypeEnum type );

private:
    std::string _name;
    std::string _symbol;
    std::string _icon;
    CurrencyTypeEnum _type;
};

} // namespace Domain

#endif // CURRENCY_H
