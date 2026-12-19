#ifndef HUBHOTSPOT_H
#define HUBHOTSPOT_H

#include <string>
#include <vector>

#include <json/json.h>

#include <Domain/Action/ActionType.h>

#include "HotspotType.h"

namespace Domain {

class HubHotspot {
public:
    HubHotspot();

    Json::Value toJson() const;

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

    HotspotType type() const;
    void setType( HotspotType type );

    ActionType actionType() const;
    std::string screen() const;

    const std::vector<std::string>& stock() const;
    void setStock( const std::vector<std::string>& stock );
    bool sells( const std::string& idItem ) const;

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
    std::vector<std::string> _stock;
    HotspotType _type;
    double _scale;
    int _x;
    int _y;
};

} // namespace Domain

#endif // HUBHOTSPOT_H
