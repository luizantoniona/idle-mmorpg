#include "ItemManager.h"

#include "ItemFactory.h"

namespace Manager {

ItemManager::ItemManager() :
    _categories(),
    _slots(),
    _items() {
}

void ItemManager::initialize( const std::string& itemPath ) {
    _categories = Manager::ItemFactory::createCategories( itemPath );
    _slots = Manager::ItemFactory::createSlots( itemPath, _categories );
    _items = Manager::ItemFactory::createItems( itemPath, _categories );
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
