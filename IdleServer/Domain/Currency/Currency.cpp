#include "Currency.h"

#include "CurrencyHelper.h"

namespace Domain {

Currency::Currency() :
    _name( "" ),
    _symbol( "" ),
    _icon( "" ),
    _type( CurrencyTypeEnum::UNKNOWN ) {
}

Json::Value Currency::toJson() const {
    Json::Value values;
    values[ "type" ] = CurrencyHelper::typeToString( _type );
    values[ "name" ] = _name;
    values[ "symbol" ] = _symbol;
    values[ "icon" ] = _icon;
    return values;
}

std::string Currency::name() const {
    return _name;
}

void Currency::setName( const std::string& name ) {
    _name = name;
}

std::string Currency::symbol() const {
    return _symbol;
}

void Currency::setSymbol( const std::string& symbol ) {
    _symbol = symbol;
}

std::string Currency::icon() const {
    return _icon;
}

void Currency::setIcon( const std::string& icon ) {
    _icon = icon;
}

CurrencyTypeEnum Currency::type() const {
    return _type;
}

void Currency::setType( CurrencyTypeEnum type ) {
    _type = type;
}

} // namespace Domain
