#include "ActivityHotspot.h"

namespace Domain {

ActivityHotspot::ActivityHotspot( HotspotType type ) :
    HubHotspot( type ) {
}

ActionType ActivityHotspot::actionType() const {
    switch ( type() ) {
    case HotspotType::TRAIN:
        return ActionType::TRAIN;
    case HotspotType::MINING:
        return ActionType::MINING;
    case HotspotType::WOODCUTTING:
        return ActionType::WOODCUTTING;
    case HotspotType::FISHING:
        return ActionType::FISHING;
    case HotspotType::HERBALISM:
        return ActionType::HERBALISM;
    default:
        return ActionType::UNKNOWN;
    }
}

std::string ActivityHotspot::screen() const {
    switch ( type() ) {
    case HotspotType::TRAIN:
        return "training";
    case HotspotType::MINING:
        return "mining";
    case HotspotType::WOODCUTTING:
        return "woodcutting";
    case HotspotType::FISHING:
        return "fishing";
    case HotspotType::HERBALISM:
        return "herbalism";
    default:
        return "";
    }
}

MapPresenceEnum ActivityHotspot::mapPresence() const {
    return MapPresenceEnum::ICON;
}

} // namespace Domain
