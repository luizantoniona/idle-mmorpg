#ifndef HUBHOTSPOT_H
#define HUBHOTSPOT_H

#include <string>

#include <json/json.h>

#include <Domain/Action/ActionType.h>

#include "HotspotType.h"
#include "MapPresenceEnum.h"

namespace Domain {

class HubHotspot {
public:
    explicit HubHotspot( HotspotType type );
    virtual ~HubHotspot() = default;

    Json::Value toJson() const;

    virtual ActionType actionType() const;
    virtual std::string screen() const;
    virtual MapPresenceEnum mapPresence() const = 0;

    std::string id() const;
    void setId( const std::string& id );

    std::string label() const;
    void setLabel( const std::string& label );

    std::string caption() const;
    void setCaption( const std::string& caption );

    std::string tone() const;
    void setTone( const std::string& tone );

    std::string art() const;
    void setArt( const std::string& art );

    std::string screenArt() const;
    void setScreenArt( const std::string& screenArt );

    HotspotType type() const;

    double scale() const;
    void setScale( double scale );

    int x() const;
    void setX( int x );

    int y() const;
    void setY( int y );

private:
    std::string _id;
    std::string _label;
    std::string _caption;
    std::string _tone;
    std::string _art;
    std::string _screenArt;
    double _scale;
    HotspotType _type;
    int _x;
    int _y;
};

} // namespace Domain

#endif // HUBHOTSPOT_H
