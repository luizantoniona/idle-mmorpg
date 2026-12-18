#ifndef APPEARANCEFACTORY_H
#define APPEARANCEFACTORY_H

#include <string>

#include <Domain/Appearance/AppearanceCatalog.h>

namespace Manager {

class AppearanceFactory {
public:
    static Domain::AppearanceCatalog createCatalog( const std::string& appearancePath );

private:
    static bool isHexColor( const std::string& color );
};

} // namespace Manager

#endif // APPEARANCEFACTORY_H
