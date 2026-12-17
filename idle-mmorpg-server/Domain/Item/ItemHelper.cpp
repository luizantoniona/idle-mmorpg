#include "ItemHelper.h"

namespace Domain {

bool ItemHelper::isCurrencyId( const std::string& id ) {
    return id == "coin_copper" || id == "coin_silver" || id == "coin_gold";
}

} // namespace Domain
