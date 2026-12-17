#ifndef ITEMHELPER_H
#define ITEMHELPER_H

#include <string>

namespace Domain {

class ItemHelper {
public:
    static bool isCurrencyId( const std::string& id );
};

} // namespace Domain

#endif // ITEMHELPER_H
