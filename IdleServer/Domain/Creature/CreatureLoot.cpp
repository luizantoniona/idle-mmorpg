#include "CreatureLoot.h"

namespace Domain {

CreatureLoot::CreatureLoot() :
    _id( "" ),
    _currency( CurrencyTypeEnum::UNKNOWN ),
    _chance( 0.0 ),
    _minAmount( 0 ),
    _maxAmount( 0 ) {
}

bool CreatureLoot::isCurrency() const {
    return _currency != CurrencyTypeEnum::UNKNOWN;
}

std::string CreatureLoot::id() const {
    return _id;
}

void CreatureLoot::setId( const std::string& id ) {
    _id = id;
}

CurrencyTypeEnum CreatureLoot::currency() const {
    return _currency;
}

void CreatureLoot::setCurrency( CurrencyTypeEnum currency ) {
    _currency = currency;
}

double CreatureLoot::chance() const {
    return _chance;
}

void CreatureLoot::setChance( double chance ) {
    _chance = chance;
}

int CreatureLoot::minAmount() const {
    return _minAmount;
}

void CreatureLoot::setMinAmount( int minAmount ) {
    _minAmount = minAmount;
}

int CreatureLoot::maxAmount() const {
    return _maxAmount;
}

void CreatureLoot::setMaxAmount( int maxAmount ) {
    _maxAmount = maxAmount;
}

} // namespace Domain
