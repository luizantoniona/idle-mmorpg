#include "MerchantHotspot.h"

#include <algorithm>

namespace Domain {

MerchantHotspot::MerchantHotspot() :
    HubHotspot( HotspotType::MERCHANT ),
    _stock() {
}

std::string MerchantHotspot::screen() const {
    return "shop";
}

MapPresenceEnum MerchantHotspot::mapPresence() const {
    return MapPresenceEnum::ICON;
}

const std::vector<std::string>& MerchantHotspot::stock() const {
    return _stock;
}

void MerchantHotspot::setStock( const std::vector<std::string>& stock ) {
    _stock = stock;
}

bool MerchantHotspot::sells( const std::string& idItem ) const {
    return std::find( _stock.begin(), _stock.end(), idItem ) != _stock.end();
}

} // namespace Domain
