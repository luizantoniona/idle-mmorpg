#include "AppearanceOption.h"

namespace Domain {

AppearanceOption::AppearanceOption() :
    _layers(),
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

    if ( !_layers.empty() ) {
        Json::Value layersJson( Json::objectValue );

        for ( const auto& [ layer, idImage ] : _layers ) {
            layersJson[ layer ] = idImage;
        }

        values[ "layers" ] = layersJson;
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

const std::map<std::string, std::string>& AppearanceOption::layers() const {
    return _layers;
}

void AppearanceOption::setLayer( const std::string& layer, const std::string& idImage ) {
    _layers[ layer ] = idImage;
}

} // namespace Domain
