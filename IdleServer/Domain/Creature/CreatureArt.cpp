#include "CreatureArt.h"

namespace Domain {

CreatureArt::CreatureArt() :
    _layers(),
    _x( 0.0 ),
    _y( 0.0 ),
    _width( 0.0 ),
    _height( 0.0 ) {
}

Json::Value CreatureArt::toJson() const {
    Json::Value values;

    Json::Value viewBoxJson( Json::arrayValue );
    viewBoxJson.append( _x );
    viewBoxJson.append( _y );
    viewBoxJson.append( _width );
    viewBoxJson.append( _height );
    values[ "viewBox" ] = viewBoxJson;

    Json::Value layersJson( Json::arrayValue );
    for ( const auto& layer : _layers ) {
        Json::Value layerJson;
        layerJson[ "id" ] = layer.id();
        layerJson[ "image" ] = layer.image();
        layersJson.append( layerJson );
    }
    values[ "layers" ] = layersJson;

    return values;
}

double CreatureArt::x() const {
    return _x;
}

double CreatureArt::y() const {
    return _y;
}

double CreatureArt::width() const {
    return _width;
}

double CreatureArt::height() const {
    return _height;
}

void CreatureArt::setViewBox( double x, double y, double width, double height ) {
    _x = x;
    _y = y;
    _width = width;
    _height = height;
}

std::vector<CreatureArtLayer> CreatureArt::layers() const {
    return _layers;
}

void CreatureArt::addLayer( const CreatureArtLayer& layer ) {
    _layers.push_back( layer );
}

} // namespace Domain
