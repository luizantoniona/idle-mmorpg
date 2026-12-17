#include "HubCost.h"

namespace Domain {

HubCost::HubCost() :
    _id( "" ),
    _amount( 0 ) {
}

std::string HubCost::id() const {
    return _id;
}

void HubCost::setId( const std::string& id ) {
    _id = id;
}

int HubCost::amount() const {
    return _amount;
}

void HubCost::setAmount( int amount ) {
    _amount = amount;
}

} // namespace Domain
