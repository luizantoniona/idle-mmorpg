#ifndef HUBCOST_H
#define HUBCOST_H

#include <string>

#include <json/json.h>

#include <Domain/Currency/CurrencyTypeEnum.h>

namespace Domain {

class HubCost {
public:
    HubCost();

    static HubCost fromJson( const Json::Value& json );
    Json::Value toJson() const;

    bool isCurrency() const;
    bool isValid() const;

    std::string id() const;
    void setId( const std::string& id );

    CurrencyTypeEnum currency() const;
    void setCurrency( CurrencyTypeEnum currency );

    int amount() const;
    void setAmount( int amount );

private:
    std::string _id;
    CurrencyTypeEnum _currency;
    int _amount;
};

} // namespace Domain

#endif // HUBCOST_H
