#include "ItemManager.h"

#include "ItemFactory.h"

namespace Manager {

ItemManager::ItemManager() :
    _categories(),
    _slots(),
    _items(),
    _masteries(),
    _spells() {
}

void ItemManager::initialize( const std::string& itemPath ) {
    Manager::ItemFactory::createTypes( itemPath, _categories, _items, _masteries, _spells );
    _slots = Manager::ItemFactory::createSlots( itemPath, _categories );
}

std::unordered_map<Domain::SkillType, std::unique_ptr<Domain::Skill>> ItemManager::takeMasteries() {
    return std::move( _masteries );
}

std::unordered_map<std::string, std::unique_ptr<Domain::Spell>> ItemManager::takeSpells() {
    return std::move( _spells );
}

const Domain::Item* ItemManager::itemById( const std::string& idItem ) const {
    auto it = _items.find( idItem );

    if ( it != _items.end() ) {
        return it->second.get();
    }

    return nullptr;
}

const Domain::ItemCategory* ItemManager::categoryById( const std::string& idCategory ) const {
    auto it = _categories.find( idCategory );

    if ( it != _categories.end() ) {
        return it->second.get();
    }

    return nullptr;
}

const std::vector<Domain::EquipmentSlot>& ItemManager::slots() const {
    return _slots;
}

const Domain::EquipmentSlot* ItemManager::slotById( const std::string& idSlot ) const {
    for ( const auto& slot : _slots ) {
        if ( slot.id() == idSlot ) {
            return &slot;
        }
    }

    return nullptr;
}

} // namespace Manager
