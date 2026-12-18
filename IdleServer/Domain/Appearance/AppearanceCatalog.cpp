#include "AppearanceCatalog.h"

namespace Domain {

AppearanceCatalog::AppearanceCatalog() :
    _options() {
}

const std::vector<std::string>& AppearanceCatalog::fields() {
    static const std::vector<std::string> FIELDS = { FIELD_BODY, FIELD_SKIN_TONE, FIELD_HAIR, FIELD_HAIR_COLOR };
    return FIELDS;
}

Json::Value AppearanceCatalog::toJson() const {
    Json::Value values;

    for ( const std::string& field : fields() ) {
        Json::Value optionsJson( Json::arrayValue );

        for ( const AppearanceOption& option : options( field ) ) {
            optionsJson.append( option.toJson() );
        }

        values[ field ] = optionsJson;
    }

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

} // namespace Domain
