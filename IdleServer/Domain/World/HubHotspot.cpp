#include "HubHotspot.h"

#include "HotspotHelper.h"

namespace Domain {

HubHotspot::HubHotspot( HotspotType type ) :
    _id( "" ),
    _label( "" ),
    _caption( "" ),
    _tone( "action" ),
    _art( "" ),
    _screenArt( "" ),
    _scale( 1.0 ),
    _type( type ),
    _x( 0 ),
    _y( 0 ) {
}

Json::Value HubHotspot::toJson() const {
    Json::Value values;
    values[ "id" ] = _id;
    values[ "type" ] = HotspotHelper::typeToString( _type );
    values[ "label" ] = _label;
    values[ "caption" ] = _caption;
    values[ "tone" ] = _tone;
    values[ "x" ] = _x;
    values[ "y" ] = _y;

    if ( actionType() != ActionType::UNKNOWN ) {
        values[ "actionType" ] = static_cast<int>( actionType() );
    }

    if ( !screen().empty() ) {
        values[ "screen" ] = screen();
    }

    if ( !_art.empty() ) {
        values[ "art" ] = _art;
        values[ "scale" ] = _scale;
    }

    if ( !_screenArt.empty() ) {
        values[ "screenArt" ] = _screenArt;
    }

    return values;
}

ActionType HubHotspot::actionType() const {
    return ActionType::UNKNOWN;
}

std::string HubHotspot::screen() const {
    return "";
}

std::string HubHotspot::id() const {
    return _id;
}

void HubHotspot::setId( const std::string& id ) {
    _id = id;
}

std::string HubHotspot::label() const {
    return _label;
}

void HubHotspot::setLabel( const std::string& label ) {
    _label = label;
}

std::string HubHotspot::caption() const {
    return _caption;
}

void HubHotspot::setCaption( const std::string& caption ) {
    _caption = caption;
}

std::string HubHotspot::tone() const {
    return _tone;
}

void HubHotspot::setTone( const std::string& tone ) {
    _tone = tone;
}

std::string HubHotspot::art() const {
    return _art;
}

void HubHotspot::setArt( const std::string& art ) {
    _art = art;
}

std::string HubHotspot::screenArt() const {
    return _screenArt;
}

void HubHotspot::setScreenArt( const std::string& screenArt ) {
    _screenArt = screenArt;
}

HotspotType HubHotspot::type() const {
    return _type;
}

double HubHotspot::scale() const {
    return _scale;
}

void HubHotspot::setScale( double scale ) {
    _scale = scale;
}

int HubHotspot::x() const {
    return _x;
}

void HubHotspot::setX( int x ) {
    _x = x;
}

int HubHotspot::y() const {
    return _y;
}

void HubHotspot::setY( int y ) {
    _y = y;
}

} // namespace Domain
