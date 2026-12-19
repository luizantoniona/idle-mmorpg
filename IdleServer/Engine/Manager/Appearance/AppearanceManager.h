#ifndef APPEARANCEMANAGER_H
#define APPEARANCEMANAGER_H

#include <string>

#include <Domain/Appearance/AppearanceCatalog.h>

namespace Manager {

class AppearanceManager {
public:
    AppearanceManager();

    void initialize( const std::string& appearancePath );

    const Domain::AppearanceCatalog& catalog() const;

private:
    Domain::AppearanceCatalog _catalog;
};

} // namespace Manager

#endif // APPEARANCEMANAGER_H
