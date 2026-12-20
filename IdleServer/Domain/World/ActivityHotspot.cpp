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

MapPresenceEnum ActivityHotspot::mapPresence() const {
    return MapPresenceEnum::ICON;
}

} // namespace Domain
