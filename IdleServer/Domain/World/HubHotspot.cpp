#include "HubHotspot.h"

namespace Domain {

HubHotspot::HubHotspot() :
    _id( "" ),
    _label( "" ),
    _caption( "" ),
    _tone( "action" ),
    _screen( "" ),
    _actionType( ActionType::UNKNOWN ),
    _x( 0 ),
    _y( 0 ) {
}

Json::Value HubHotspot::toJson() const {
    Json::Value values;
    values[ "id" ] = _id;
    values[ "label" ] = _label;
    values[ "caption" ] = _caption;
    values[ "tone" ] = _tone;
    values[ "x" ] = _x;
    values[ "y" ] = _y;

    if ( _actionType != ActionType::UNKNOWN ) {
        values[ "actionType" ] = static_cast<int>( _actionType );
    }

    if ( !_screen.empty() ) {
        values[ "screen" ] = _screen;
    }

    return values;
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

std::string HubHotspot::screen() const {
    return _screen;
}

void HubHotspot::setScreen( const std::string& screen ) {
    _screen = screen;
}

ActionType HubHotspot::actionType() const {
    return _actionType;
}

void HubHotspot::setActionType( ActionType actionType ) {
    _actionType = actionType;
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
