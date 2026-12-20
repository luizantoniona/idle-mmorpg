#include "HubSceneLayer.h"

namespace Domain {

HubSceneLayer::HubSceneLayer() :
    _image( "" ),
    _parallax( 0.0 ),
    _front( false ) {
}

HubSceneLayer::HubSceneLayer( const std::string& image, double parallax, bool front ) :
    _image( image ),
    _parallax( parallax ),
    _front( front ) {
}

Json::Value HubSceneLayer::toJson() const {
    Json::Value values;
    values[ "image" ] = _image;
    values[ "parallax" ] = _parallax;
    values[ "front" ] = _front;

    return values;
}

std::string HubSceneLayer::image() const {
    return _image;
}

double HubSceneLayer::parallax() const {
    return _parallax;
}

bool HubSceneLayer::front() const {
    return _front;
}

} // namespace Domain
