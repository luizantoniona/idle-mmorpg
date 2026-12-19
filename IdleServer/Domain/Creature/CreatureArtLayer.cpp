#include "CreatureArtLayer.h"

namespace Domain {

CreatureArtLayer::CreatureArtLayer() :
    _id( "" ),
    _image( "" ) {
}

CreatureArtLayer::CreatureArtLayer( const std::string& id, const std::string& image ) :
    _id( id ),
    _image( image ) {
}

std::string CreatureArtLayer::id() const {
    return _id;
}

std::string CreatureArtLayer::image() const {
    return _image;
}

} // namespace Domain
