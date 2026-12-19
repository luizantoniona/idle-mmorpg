#include "AppearanceManager.h"

#include "AppearanceFactory.h"

namespace Manager {

AppearanceManager::AppearanceManager() :
    _catalog() {
}

void AppearanceManager::initialize( const std::string& appearancePath ) {
    _catalog = AppearanceFactory::createCatalog( appearancePath );
}

const Domain::AppearanceCatalog& AppearanceManager::catalog() const {
    return _catalog;
}

} // namespace Manager
