#include "AppearanceOption.h"

namespace Domain {

AppearanceOption::AppearanceOption() :
    _id( "" ),
    _name( "" ),
    _color( "" ) {
}

Json::Value AppearanceOption::toJson() const {
    Json::Value values;
    values[ "id" ] = id();
    values[ "name" ] = name();

    if ( !color().empty() ) {
        values[ "color" ] = color();
    }

    return values;
}

std::string AppearanceOption::id() const {
    return _id;
}

void AppearanceOption::setId( const std::string& id ) {
    _id = id;
}

std::string AppearanceOption::name() const {
    return _name;
}

void AppearanceOption::setName( const std::string& name ) {
    _name = name;
}

std::string AppearanceOption::color() const {
    return _color;
}

void AppearanceOption::setColor( const std::string& color ) {
    _color = color;
}

} // namespace Domain
