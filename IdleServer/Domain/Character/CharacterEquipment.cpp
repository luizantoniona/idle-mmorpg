#include "CharacterEquipment.h"

namespace Domain {

CharacterEquipment::CharacterEquipment() :
    _helmet(),
    _armor(),
    _leg(),
    _boot(),
    _weapon(),
    _offhand(),
    _amulet(),
    _ring() {
}

Json::Value CharacterEquipment::toJson() {
    Json::Value values;
    values[ "helmet" ] = helmet().toJson();
    values[ "armor" ] = armor().toJson();
    values[ "leg" ] = leg().toJson();
    values[ "boot" ] = boot().toJson();
    values[ "weapon" ] = weapon().toJson();
    values[ "offhand" ] = offhand().toJson();
    values[ "amulet" ] = amulet().toJson();
    values[ "ring" ] = ring().toJson();

    Json::Value equipment;
    equipment[ "equipment" ] = values;
    equipment[ "outfit" ] = outfitToJson();
    return equipment;
}

Json::Value CharacterEquipment::outfitToJson() {
    Json::Value outfit( Json::objectValue );

    for ( CharacterEquipmentItem* slot : { &_helmet, &_armor, &_leg, &_boot, &_weapon, &_offhand } ) {
        if ( !slot->item() ) {
            continue;
        }

        for ( const auto& [ layer, idImage ] : slot->item()->layers() ) {
            outfit[ layer ] = idImage;
        }
    }

    return outfit;
}

CharacterEquipmentItem& CharacterEquipment::helmet() {
    return _helmet;
}

void CharacterEquipment::setHelmet( const CharacterEquipmentItem& helmet ) {
    _helmet = helmet;
}

CharacterEquipmentItem& CharacterEquipment::armor() {
    return _armor;
}

void CharacterEquipment::setArmor( const CharacterEquipmentItem& armor ) {
    _armor = armor;
}

CharacterEquipmentItem& CharacterEquipment::leg() {
    return _leg;
}

void CharacterEquipment::setLeg( const CharacterEquipmentItem& leg ) {
    _leg = leg;
}

CharacterEquipmentItem& CharacterEquipment::boot() {
    return _boot;
}

void CharacterEquipment::setBoot( const CharacterEquipmentItem& boot ) {
    _boot = boot;
}

CharacterEquipmentItem& CharacterEquipment::weapon() {
    return _weapon;
}

void CharacterEquipment::setWeapon( const CharacterEquipmentItem& weapon ) {
    _weapon = weapon;
}

CharacterEquipmentItem& CharacterEquipment::offhand() {
    return _offhand;
}

void CharacterEquipment::setOffhand( const CharacterEquipmentItem& offhand ) {
    _offhand = offhand;
}

CharacterEquipmentItem& CharacterEquipment::amulet() {
    return _amulet;
}

void CharacterEquipment::setAmulet( const CharacterEquipmentItem& amulet ) {
    _amulet = amulet;
}

CharacterEquipmentItem& CharacterEquipment::ring() {
    return _ring;
}

void CharacterEquipment::setRing( const CharacterEquipmentItem& ring ) {
    _ring = ring;
}

CharacterEquipmentItem* CharacterEquipment::slotById( const std::string& idSlot ) {
    if ( idSlot == "HELMET" ) {
        return &_helmet;
    }
    if ( idSlot == "ARMOR" ) {
        return &_armor;
    }
    if ( idSlot == "LEG" ) {
        return &_leg;
    }
    if ( idSlot == "BOOT" ) {
        return &_boot;
    }
    if ( idSlot == "WEAPON" ) {
        return &_weapon;
    }
    if ( idSlot == "OFFHAND" ) {
        return &_offhand;
    }
    if ( idSlot == "AMULET" ) {
        return &_amulet;
    }
    if ( idSlot == "RING" ) {
        return &_ring;
    }

    return nullptr;
}

} // namespace Domain
