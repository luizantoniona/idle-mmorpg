#ifndef ITEMMANAGER_H
#define ITEMMANAGER_H

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include <Domain/Item/EquipmentSlot.h>
#include <Domain/Item/Item.h>
#include <Domain/Item/ItemCategory.h>
#include <Domain/Skill/Skill.h>
#include <Domain/Spell/Spell.h>

namespace Manager {

class ItemManager {
public:
    ItemManager();

    void initialize( const std::string& itemPath );

    const Domain::Item* itemById( const std::string& idItem ) const;

    const Domain::ItemCategory* categoryById( const std::string& idCategory ) const;

    const std::vector<Domain::EquipmentSlot>& slots() const;
    const Domain::EquipmentSlot* slotById( const std::string& idSlot ) const;

    std::unordered_map<Domain::SkillType, std::unique_ptr<Domain::Skill>> takeMasteries();
    std::unordered_map<std::string, std::unique_ptr<Domain::Spell>> takeSpells();

private:
    std::unordered_map<std::string, std::unique_ptr<Domain::ItemCategory>> _categories;
    std::vector<Domain::EquipmentSlot> _slots;
    std::unordered_map<std::string, std::unique_ptr<Domain::Item>> _items;
    std::unordered_map<Domain::SkillType, std::unique_ptr<Domain::Skill>> _masteries;
    std::unordered_map<std::string, std::unique_ptr<Domain::Spell>> _spells;
};

} // namespace Manager

#endif // ITEMMANAGER_H
