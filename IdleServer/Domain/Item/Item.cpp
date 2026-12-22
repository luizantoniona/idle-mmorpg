#include "Item.h"

namespace Domain {

Item::Item() :
    _id( "" ),
    _type( "" ),
    _category( "" ),
    _categoryDefinition( nullptr ),
    _layers(),
    _name( "" ),
    _description( "" ),
    _icon( "" ),
    _attackSpeed( 0.0 ),
    _price( 0 ),
    _bonus(),
    _combat(),
    _effect() {
}

Json::Value Item::toJson() const {
    Json::Value root;
    root[ "id" ] = _id;
    root[ "type" ] = _type;
    root[ "category" ] = _category;
    root[ "usable" ] = _categoryDefinition && _categoryDefinition->usable();
    root[ "name" ] = _name;
    root[ "description" ] = _description;
    root[ "icon" ] = _icon;
    root[ "price" ] = _price;

    root[ "bonus" ] = _bonus.toJson();
    root[ "combat" ] = _combat.toJson();
    root[ "effect" ] = _effect.toJson();

    return root;
}

std::string Item::id() const {
    return _id;
}

void Item::setId( const std::string& id ) {
    _id = id;
}

std::string Item::type() const {
    return _type;
}

void Item::setType( const std::string& type ) {
    _type = type;
}

std::string Item::category() const {
    return _category;
}

void Item::setCategory( const std::string& category ) {
    _category = category;
}

const ItemCategory* Item::categoryDefinition() const {
    return _categoryDefinition;
}

void Item::setCategoryDefinition( const ItemCategory* categoryDefinition ) {
    _categoryDefinition = categoryDefinition;
}

const std::map<std::string, std::string>& Item::layers() const {
    return _layers;
}

void Item::setLayers( const std::map<std::string, std::string>& layers ) {
    _layers = layers;
}

std::string Item::name() const {
    return _name;
}

void Item::setName( const std::string& name ) {
    _name = name;
}

std::string Item::description() const {
    return _description;
}

void Item::setDescription( const std::string& description ) {
    _description = description;
}

std::string Item::icon() const {
    return _icon;
}

void Item::setIcon( const std::string& icon ) {
    _icon = icon;
}

int Item::price() const {
    return _price;
}

void Item::setPrice( int price ) {
    _price = price;
}

double Item::attackSpeed() const {
    return _attackSpeed;
}

void Item::setAttackSpeed( double attackSpeed ) {
    _attackSpeed = attackSpeed;
}

ItemBonus Item::bonus() const {
    return _bonus;
}

void Item::setBonus( const ItemBonus& bonus ) {
    _bonus = bonus;
}

ItemCombat Item::combat() const {
    return _combat;
}

void Item::setCombat( const ItemCombat& combat ) {
    _combat = combat;
}

ItemEffect Item::effect() const {
    return _effect;
}

void Item::setEffect( const ItemEffect& effect ) {
    _effect = effect;
}

} // namespace Domain
