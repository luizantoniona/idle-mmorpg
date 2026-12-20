#include "ScreenHotspot.h"

namespace Domain {

ScreenHotspot::ScreenHotspot( HotspotType type ) :
    HubHotspot( type ) {
}

std::string ScreenHotspot::screen() const {
    switch ( type() ) {
    case HotspotType::COMBAT:
        return "combat";
    case HotspotType::MAP:
        return "map";
    case HotspotType::HERO:
        return "hero";
    case HotspotType::BAG:
        return "bag";
    default:
        return "";
    }
}

MapPresenceEnum ScreenHotspot::mapPresence() const {
    switch ( type() ) {
    case HotspotType::COMBAT:
        return MapPresenceEnum::ICON;
    default:
        return MapPresenceEnum::NONE;
    }
}

} // namespace Domain
