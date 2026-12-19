#ifndef APPEARANCEFACTORY_H
#define APPEARANCEFACTORY_H

#include <string>

#include <json/json.h>

#include <Domain/Appearance/AppearanceCatalog.h>

namespace Manager {

class AppearanceFactory {
public:
    static Domain::AppearanceCatalog createCatalog( const std::string& appearancePath );

private:
    static bool loadLayers( const std::string& appearancePath, const std::string& field, const Json::Value& optionJson, Domain::AppearanceOption& option );
    static void loadSalonFields( const Json::Value& catalogJson, Domain::AppearanceCatalog& catalog );
    static bool isHexColor( const std::string& color );
};

} // namespace Manager

#endif // APPEARANCEFACTORY_H
