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

} // namespace Domain
