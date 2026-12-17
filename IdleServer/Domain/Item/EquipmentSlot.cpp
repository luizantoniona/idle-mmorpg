#include "EquipmentSlot.h"

#include <algorithm>

namespace Domain {

EquipmentSlot::EquipmentSlot() :
    _categories(),
    _id( "" ),
    _name( "" ) {
}

Json::Value EquipmentSlot::toJson() const {
    Json::Value root;
    root[ "id" ] = _id;
    root[ "name" ] = _name;

    Json::Value categoriesJson( Json::arrayValue );

    for ( const auto& category : _categories ) {
        categoriesJson.append( category );
    }

    root[ "categories" ] = categoriesJson;

    return root;
}

std::string EquipmentSlot::id() const {
    return _id;
}

void EquipmentSlot::setId( const std::string& id ) {
    _id = id;
}

std::string EquipmentSlot::name() const {
    return _name;
}

void EquipmentSlot::setName( const std::string& name ) {
    _name = name;
}

const std::vector<std::string>& EquipmentSlot::categories() const {
    return _categories;
}

void EquipmentSlot::addCategory( const std::string& category ) {
    _categories.push_back( category );
}

bool EquipmentSlot::accepts( const std::string& category ) const {
    return std::find( _categories.begin(), _categories.end(), category ) != _categories.end();
}

} // namespace Domain
