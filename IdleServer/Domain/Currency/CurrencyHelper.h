#ifndef CURRENCYHELPER_H
#define CURRENCYHELPER_H

#include <string>

#include "CurrencyTypeEnum.h"

namespace Domain {

class CurrencyHelper {
public:
    static CurrencyTypeEnum stringToType( const std::string& type );
    static std::string typeToString( CurrencyTypeEnum type );
};

} // namespace Domain

#endif // CURRENCYHELPER_H
