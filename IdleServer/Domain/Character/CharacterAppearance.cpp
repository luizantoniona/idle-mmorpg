#include "CharacterAppearance.h"

#include <Domain/Appearance/AppearanceCatalog.h>

namespace Domain {

CharacterAppearance::CharacterAppearance() :
    _values() {
}

Json::Value CharacterAppearance::toJson() const {
    Json::Value values;

    for ( const std::string& field : AppearanceCatalog::fields() ) {
        values[ field ] = value( field );
    }

    return values;
}

std::string CharacterAppearance::value( const std::string& field ) const {
    auto it = _values.find( field );

    if ( it == _values.end() ) {
        return "";
    }

    return it->second;
}

void CharacterAppearance::setValue( const std::string& field, const std::string& idOption ) {
    _values[ field ] = idOption;
}

} // namespace Domain
