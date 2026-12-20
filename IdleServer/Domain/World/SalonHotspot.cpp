#include "SalonHotspot.h"

namespace Domain {

SalonHotspot::SalonHotspot() :
    HubHotspot( HotspotType::SALON ) {
}

std::string SalonHotspot::screen() const {
    return "salon";
}

MapPresenceEnum SalonHotspot::mapPresence() const {
    return MapPresenceEnum::ICON;
}

} // namespace Domain
