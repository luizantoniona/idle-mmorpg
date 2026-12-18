#ifndef APPEARANCECATALOG_H
#define APPEARANCECATALOG_H

#include <map>
#include <string>
#include <vector>

#include <json/json.h>

#include "AppearanceOption.h"

namespace Domain {

class AppearanceCatalog {
public:
    static constexpr const char* FIELD_BODY = "body";
    static constexpr const char* FIELD_SKIN_TONE = "skinTone";
    static constexpr const char* FIELD_HAIR = "hair";
    static constexpr const char* FIELD_HAIR_COLOR = "hairColor";

    AppearanceCatalog();

    static const std::vector<std::string>& fields();

    Json::Value toJson() const;

    void addOption( const std::string& field, const AppearanceOption& option );

    const std::vector<AppearanceOption>& options( const std::string& field ) const;

    bool contains( const std::string& field, const std::string& idOption ) const;

    std::string defaultId( const std::string& field ) const;

private:
    std::map<std::string, std::vector<AppearanceOption>> _options;
};

} // namespace Domain

#endif // APPEARANCECATALOG_H
