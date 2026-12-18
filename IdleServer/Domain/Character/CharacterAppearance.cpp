#include "CharacterAppearance.h"

namespace Domain {

CharacterAppearance::CharacterAppearance() :
    _body( "" ),
    _skinTone( "" ),
    _hair( "" ),
    _hairColor( "" ) {
}

Json::Value CharacterAppearance::toJson() const {
    Json::Value values;
    values[ "body" ] = body();
    values[ "skinTone" ] = skinTone();
    values[ "hair" ] = hair();
    values[ "hairColor" ] = hairColor();
    return values;
}

std::string CharacterAppearance::body() const {
    return _body;
}

void CharacterAppearance::setBody( const std::string& body ) {
    _body = body;
}

std::string CharacterAppearance::skinTone() const {
    return _skinTone;
}

void CharacterAppearance::setSkinTone( const std::string& skinTone ) {
    _skinTone = skinTone;
}

std::string CharacterAppearance::hair() const {
    return _hair;
}

void CharacterAppearance::setHair( const std::string& hair ) {
    _hair = hair;
}

std::string CharacterAppearance::hairColor() const {
    return _hairColor;
}

void CharacterAppearance::setHairColor( const std::string& hairColor ) {
    _hairColor = hairColor;
}

} // namespace Domain
