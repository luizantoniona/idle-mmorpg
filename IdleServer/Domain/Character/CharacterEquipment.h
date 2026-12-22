#ifndef CHARACTEREQUIPMENT_H
#define CHARACTEREQUIPMENT_H

#include <string>

#include <json/json.h>

#include "CharacterEquipmentItem.h"

namespace Domain {

class CharacterEquipment {
public:
    CharacterEquipment();

    Json::Value toJson();
    Json::Value outfitToJson();

    CharacterEquipmentItem& helmet();
    void setHelmet( const CharacterEquipmentItem& helmet );

    CharacterEquipmentItem& armor();
    void setArmor( const CharacterEquipmentItem& armor );

    CharacterEquipmentItem& leg();
    void setLeg( const CharacterEquipmentItem& leg );

    CharacterEquipmentItem& boot();
    void setBoot( const CharacterEquipmentItem& boot );

    CharacterEquipmentItem& weapon();
    void setWeapon( const CharacterEquipmentItem& weapon );

    CharacterEquipmentItem& offhand();
    void setOffhand( const CharacterEquipmentItem& offhand );

    CharacterEquipmentItem& amulet();
    void setAmulet( const CharacterEquipmentItem& amulet );

    CharacterEquipmentItem& ring();
    void setRing( const CharacterEquipmentItem& ring );

    CharacterEquipmentItem* slotById( const std::string& idSlot );

private:
    CharacterEquipmentItem _helmet;
    CharacterEquipmentItem _armor;
    CharacterEquipmentItem _leg;
    CharacterEquipmentItem _boot;

    CharacterEquipmentItem _weapon;
    CharacterEquipmentItem _offhand;

    CharacterEquipmentItem _amulet;
    CharacterEquipmentItem _ring;
};

} // namespace Domain

#endif // CHARACTEREQUIPMENT_H
