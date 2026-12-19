#include "HubCost.h"

#include <Domain/Currency/CurrencyHelper.h>

namespace Domain {

HubCost::HubCost() :
    _id( "" ),
    _currency( CurrencyTypeEnum::UNKNOWN ),
    _amount( 0 ) {
}

HubCost HubCost::fromJson( const Json::Value& json ) {
    HubCost cost;

    const std::string type = json.get( "type", "" ).asString();

    if ( type == "ITEM" ) {
        cost.setId( json.get( "id", "" ).asString() );

    } else {
        cost.setCurrency( CurrencyHelper::stringToType( type ) );
    }

    cost.setAmount( json.get( "amount", 0 ).asInt() );

    return cost;
}

Json::Value HubCost::toJson() const {
    Json::Value values;

    if ( isCurrency() ) {
        values[ "type" ] = CurrencyHelper::typeToString( _currency );

    } else {
        values[ "type" ] = "ITEM";
        values[ "id" ] = _id;
    }

    values[ "amount" ] = _amount;

    return values;
}

bool HubCost::isCurrency() const {
    return _currency != CurrencyTypeEnum::UNKNOWN;
}

bool HubCost::isValid() const {
    return _amount > 0 && ( isCurrency() || !_id.empty() );
}

std::string HubCost::id() const {
    return _id;
}

void HubCost::setId( const std::string& id ) {
    _id = id;
}

CurrencyTypeEnum HubCost::currency() const {
    return _currency;
}

void HubCost::setCurrency( CurrencyTypeEnum currency ) {
    _currency = currency;
}

int HubCost::amount() const {
    return _amount;
}

void HubCost::setAmount( int amount ) {
    _amount = amount;
}

} // namespace Domain
