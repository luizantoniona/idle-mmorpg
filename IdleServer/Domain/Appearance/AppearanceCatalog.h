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
    static constexpr const char* FIELD_FACE = "face";
    static constexpr const char* FIELD_EARS = "ears";
    static constexpr const char* FIELD_NOSE = "nose";
    static constexpr const char* FIELD_EYES = "eyes";
    static constexpr const char* FIELD_EYE_COLOR = "eyeColor";
    static constexpr const char* FIELD_MOUTH = "mouth";
    static constexpr const char* FIELD_HAIR = "hair";
    static constexpr const char* FIELD_HAIR_COLOR = "hairColor";
    static constexpr const char* FIELD_BEARD = "beard";

    AppearanceCatalog();

    static const std::vector<std::string>& fields();

    Json::Value toJson() const;

    void addOption( const std::string& field, const AppearanceOption& option );

    const std::vector<AppearanceOption>& options( const std::string& field ) const;

    bool contains( const std::string& field, const std::string& idOption ) const;

    std::string defaultId( const std::string& field ) const;

    void addSalonField( const std::string& field );

    bool isSalonField( const std::string& field ) const;

private:
    std::map<std::string, std::vector<AppearanceOption>> _options;
    std::vector<std::string> _salonFields;
};

} // namespace Domain

#endif // APPEARANCECATALOG_H
