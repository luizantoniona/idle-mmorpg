#ifndef EQUIPMENTSLOT_H
#define EQUIPMENTSLOT_H

#include <string>
#include <vector>

#include <json/json.h>

namespace Domain {

class EquipmentSlot {
public:
    EquipmentSlot();

    Json::Value toJson() const;

    std::string id() const;
    void setId( const std::string& id );

    std::string name() const;
    void setName( const std::string& name );

    const std::vector<std::string>& categories() const;
    void addCategory( const std::string& category );

    bool accepts( const std::string& category ) const;

private:
    std::vector<std::string> _categories;
    std::string _id;
    std::string _name;
};

} // namespace Domain

#endif // EQUIPMENTSLOT_H
