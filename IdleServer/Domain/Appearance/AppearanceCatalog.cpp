#include "AppearanceCatalog.h"

#include <algorithm>

namespace Domain {

AppearanceCatalog::AppearanceCatalog() :
    _options(),
    _salonFields() {
}

const std::vector<std::string>& AppearanceCatalog::fields() {
    static const std::vector<std::string> FIELDS = { FIELD_BODY, FIELD_SKIN_TONE, FIELD_FACE, FIELD_EARS, FIELD_NOSE, FIELD_EYES, FIELD_EYE_COLOR, FIELD_MOUTH, FIELD_HAIR, FIELD_HAIR_COLOR, FIELD_BEARD };
    return FIELDS;
}

Json::Value AppearanceCatalog::toJson() const {
    Json::Value optionsJson( Json::objectValue );

    for ( const std::string& field : fields() ) {
        Json::Value fieldJson( Json::arrayValue );

        for ( const AppearanceOption& option : options( field ) ) {
            fieldJson.append( option.toJson() );
        }

        optionsJson[ field ] = fieldJson;
    }

    Json::Value salonFieldsJson( Json::arrayValue );

    for ( const std::string& field : _salonFields ) {
        salonFieldsJson.append( field );
    }

    Json::Value values;
    values[ "options" ] = optionsJson;
    values[ "salonFields" ] = salonFieldsJson;
    return values;
}

void AppearanceCatalog::addOption( const std::string& field, const AppearanceOption& option ) {
    _options[ field ].push_back( option );
}

const std::vector<AppearanceOption>& AppearanceCatalog::options( const std::string& field ) const {
    static const std::vector<AppearanceOption> NO_OPTIONS;

    auto it = _options.find( field );

    if ( it == _options.end() ) {
        return NO_OPTIONS;
    }

    return it->second;
}

bool AppearanceCatalog::contains( const std::string& field, const std::string& idOption ) const {
    for ( const AppearanceOption& option : options( field ) ) {
        if ( option.id() == idOption ) {
            return true;
        }
    }

    return false;
}

std::string AppearanceCatalog::defaultId( const std::string& field ) const {
    const std::vector<AppearanceOption>& fieldOptions = options( field );

    if ( fieldOptions.empty() ) {
        return "";
    }

    return fieldOptions.front().id();
}

void AppearanceCatalog::addSalonField( const std::string& field ) {
    _salonFields.push_back( field );
}

bool AppearanceCatalog::isSalonField( const std::string& field ) const {
    return std::find( _salonFields.begin(), _salonFields.end(), field ) != _salonFields.end();
}

} // namespace Domain
