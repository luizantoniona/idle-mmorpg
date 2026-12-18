#include "CurrencyHelper.h"

#include <algorithm>
#include <array>
#include <string_view>

namespace Domain {

namespace {
constexpr std::array<std::pair<std::string_view, CurrencyTypeEnum>, static_cast<int>( CurrencyTypeEnum::UNKNOWN )> CURRENCY_TYPE_TABLE = { {
    { "CURRENCY_BASE", CurrencyTypeEnum::BASE },
    { "CURRENCY_PREMIUM", CurrencyTypeEnum::PREMIUM },
} };
}

CurrencyTypeEnum CurrencyHelper::stringToType( const std::string& type ) {
    auto it = std::find_if( CURRENCY_TYPE_TABLE.begin(), CURRENCY_TYPE_TABLE.end(), [ & ]( const auto& pair ) {
        return pair.first == type;
    } );

    return it != CURRENCY_TYPE_TABLE.end() ? it->second : CurrencyTypeEnum::UNKNOWN;
}

std::string CurrencyHelper::typeToString( CurrencyTypeEnum type ) {
    auto it = std::find_if( CURRENCY_TYPE_TABLE.begin(), CURRENCY_TYPE_TABLE.end(), [ & ]( const auto& pair ) {
        return pair.second == type;
    } );

    return it != CURRENCY_TYPE_TABLE.end() ? std::string( it->first ) : "";
}

} // namespace Domain
