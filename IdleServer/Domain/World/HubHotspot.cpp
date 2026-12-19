#include "HubHotspot.h"

#include <algorithm>

#include "HotspotHelper.h"

namespace Domain {

HubHotspot::HubHotspot() :
    _id( "" ),
    _label( "" ),
    _caption( "" ),
    _tone( "action" ),
    _art( "" ),
    _stock(),
    _type( HotspotType::UNKNOWN ),
    _scale( 1.0 ),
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

std::string HubHotspot::art() const {
    return _art;
}

void HubHotspot::setArt( const std::string& art ) {
    _art = art;
}

HotspotType HubHotspot::type() const {
    return _type;
}

void HubHotspot::setType( HotspotType type ) {
    _type = type;
}

ActionType HubHotspot::actionType() const {
    return HotspotHelper::actionType( _type );
}

std::string HubHotspot::screen() const {
    return HotspotHelper::screen( _type );
}

const std::vector<std::string>& HubHotspot::stock() const {
    return _stock;
}

void HubHotspot::setStock( const std::vector<std::string>& stock ) {
    _stock = stock;
}

bool HubHotspot::sells( const std::string& idItem ) const {
    return std::find( _stock.begin(), _stock.end(), idItem ) != _stock.end();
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
