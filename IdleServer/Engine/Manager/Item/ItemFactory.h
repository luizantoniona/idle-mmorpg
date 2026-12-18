#ifndef ITEMFACTORY_H
#define ITEMFACTORY_H

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include <json/json.h>

#include <Domain/Item/EquipmentSlot.h>
#include <Domain/Item/Item.h>
#include <Domain/Item/ItemCategory.h>
#include <Domain/Skill/Skill.h>
#include <Domain/Spell/Spell.h>

namespace Manager {

class ItemFactory {
public:
    using CategoryMap = std::unordered_map<std::string, std::unique_ptr<Domain::ItemCategory>>;
    using ItemMap = std::unordered_map<std::string, std::unique_ptr<Domain::Item>>;
    using MasteryMap = std::unordered_map<Domain::SkillType, std::unique_ptr<Domain::Skill>>;
    using SpellMap = std::unordered_map<std::string, std::unique_ptr<Domain::Spell>>;

    static void createTypes( const std::string& itemsPath, CategoryMap& categories, ItemMap& items, MasteryMap& masteries, SpellMap& spells );
    static std::vector<Domain::EquipmentSlot> createSlots( const std::string& itemsPath, const CategoryMap& categories );

private:
    static void createType( const std::string& typePath, CategoryMap& categories, ItemMap& items, MasteryMap& masteries, SpellMap& spells );
    static std::unique_ptr<Domain::Item> createItem( const Json::Value& itemJson, const Domain::ItemCategory& category, const std::string& baseDir, const std::string& typePath );
};

} // namespace Manager

#endif // ITEMFACTORY_H
