#include "HotspotHelper.h"

#include <algorithm>
#include <array>
#include <string_view>

namespace Domain {

namespace {
constexpr std::array<std::pair<std::string_view, HotspotType>, static_cast<int>( HotspotType::UNKNOWN )> HOTSPOT_TYPE_TABLE = { {
    { "TRAIN", HotspotType::TRAIN },
    { "MINING", HotspotType::MINING },
    { "WOODCUTTING", HotspotType::WOODCUTTING },
    { "FISHING", HotspotType::FISHING },
    { "HERBALISM", HotspotType::HERBALISM },

    { "COMBAT", HotspotType::COMBAT },
    { "MAP", HotspotType::MAP },
    { "HERO", HotspotType::HERO },
    { "BAG", HotspotType::BAG },
    { "SALON", HotspotType::SALON },
    { "MERCHANT", HotspotType::MERCHANT },
} };
}

HotspotType HotspotHelper::stringToType( const std::string& type ) {
    auto it = std::find_if( HOTSPOT_TYPE_TABLE.begin(), HOTSPOT_TYPE_TABLE.end(), [ & ]( const auto& pair ) {
        return pair.first == type;
    } );

    return it != HOTSPOT_TYPE_TABLE.end() ? it->second : HotspotType::UNKNOWN;
}

std::string HotspotHelper::typeToString( HotspotType type ) {
    auto it = std::find_if( HOTSPOT_TYPE_TABLE.begin(), HOTSPOT_TYPE_TABLE.end(), [ & ]( const auto& pair ) {
        return pair.second == type;
    } );

    return it != HOTSPOT_TYPE_TABLE.end() ? std::string( it->first ) : "";
}

ActionType HotspotHelper::actionType( HotspotType type ) {
    switch ( type ) {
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

std::string HotspotHelper::screen( HotspotType type ) {
    switch ( type ) {
    case HotspotType::COMBAT:
        return "combat";
    case HotspotType::MAP:
        return "map";
    case HotspotType::HERO:
        return "hero";
    case HotspotType::BAG:
        return "bag";
    case HotspotType::SALON:
        return "salon";
    case HotspotType::MERCHANT:
        return "shop";
    default:
        return "";
    }
}

bool HotspotHelper::isActivity( HotspotType type ) {
    return type != HotspotType::MAP && type != HotspotType::HERO && type != HotspotType::BAG && type != HotspotType::SALON && type != HotspotType::MERCHANT && type != HotspotType::UNKNOWN;
}

bool HotspotHelper::isMapFeature( HotspotType type ) {
    return isActivity( type ) || type == HotspotType::SALON || type == HotspotType::MERCHANT;
}

} // namespace Domain
