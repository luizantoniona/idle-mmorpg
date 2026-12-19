#ifndef CHARACTERAPPEARANCE_H
#define CHARACTERAPPEARANCE_H

#include <map>
#include <string>

#include <json/json.h>

namespace Domain {

class CharacterAppearance {
public:
    CharacterAppearance();

    Json::Value toJson() const;

    std::string value( const std::string& field ) const;
    void setValue( const std::string& field, const std::string& idOption );

private:
    std::map<std::string, std::string> _values;
};

} // namespace Domain

#endif // CHARACTERAPPEARANCE_H
