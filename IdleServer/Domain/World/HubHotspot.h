#ifndef HUBHOTSPOT_H
#define HUBHOTSPOT_H

#include <string>

#include <json/json.h>

#include <Domain/Action/ActionType.h>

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

    std::string screen() const;
    void setScreen( const std::string& screen );

    std::string art() const;
    void setArt( const std::string& art );

    ActionType actionType() const;
    void setActionType( ActionType actionType );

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
    std::string _screen;
    std::string _art;
    ActionType _actionType;
    double _scale;
    int _x;
    int _y;
};

} // namespace Domain

#endif // HUBHOTSPOT_H
