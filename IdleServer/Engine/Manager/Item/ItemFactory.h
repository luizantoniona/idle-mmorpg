#ifndef ITEMFACTORY_H
#define ITEMFACTORY_H

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include <Domain/Item/EquipmentSlot.h>
#include <Domain/Item/Item.h>
#include <Domain/Item/ItemCategory.h>

namespace Manager {

class ItemFactory {
public:
    static std::unordered_map<std::string, std::unique_ptr<Domain::ItemCategory>> createCategories( const std::string& itemsPath );
    static std::vector<Domain::EquipmentSlot> createSlots( const std::string& itemsPath, const std::unordered_map<std::string, std::unique_ptr<Domain::ItemCategory>>& categories );
    static std::unordered_map<std::string, std::unique_ptr<Domain::Item>> createItems( const std::string& itemsPath, const std::unordered_map<std::string, std::unique_ptr<Domain::ItemCategory>>& categories );

private:
    static std::unique_ptr<Domain::Item> createItem( const std::string& itemPath, const std::unordered_map<std::string, std::unique_ptr<Domain::ItemCategory>>& categories );
};

} // namespace Manager

#endif // ITEMFACTORY_H
