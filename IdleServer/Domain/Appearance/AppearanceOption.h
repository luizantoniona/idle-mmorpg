#ifndef APPEARANCEOPTION_H
#define APPEARANCEOPTION_H

#include <string>

#include <json/json.h>

namespace Domain {

class AppearanceOption {
public:
    AppearanceOption();

    Json::Value toJson() const;

    std::string id() const;
    void setId( const std::string& id );

    std::string name() const;
    void setName( const std::string& name );

    std::string color() const;
    void setColor( const std::string& color );

private:
    std::string _id;
    std::string _name;
    std::string _color;
};

} // namespace Domain

#endif // APPEARANCEOPTION_H
