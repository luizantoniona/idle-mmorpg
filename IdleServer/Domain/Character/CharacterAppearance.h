#ifndef CHARACTERAPPEARANCE_H
#define CHARACTERAPPEARANCE_H

#include <string>

#include <json/json.h>

namespace Domain {

class CharacterAppearance {
public:
    CharacterAppearance();

    Json::Value toJson() const;

    std::string body() const;
    void setBody( const std::string& body );

    std::string skinTone() const;
    void setSkinTone( const std::string& skinTone );

    std::string hair() const;
    void setHair( const std::string& hair );

    std::string hairColor() const;
    void setHairColor( const std::string& hairColor );

private:
    std::string _body;
    std::string _skinTone;
    std::string _hair;
    std::string _hairColor;
};

} // namespace Domain

#endif // CHARACTERAPPEARANCE_H
