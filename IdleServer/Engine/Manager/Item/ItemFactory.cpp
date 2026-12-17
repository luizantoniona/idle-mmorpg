#include "ItemFactory.h"

#include <iostream>

#include <Domain/Item/ItemHelper.h>
#include <Domain/Skill/SkillHelper.h>
#include <Engine/Manager/Server/ServerImageManager.h>
#include <Shared/Commons/Singleton.h>
#include <Shared/Helper/JsonHelper.h>

namespace Manager {

std::unordered_map<std::string, std::unique_ptr<Domain::ItemCategory>> ItemFactory::createCategories( const std::string& itemsPath ) {
    std::cout << "ItemFactory::createCategories" << std::endl;

    std::unordered_map<std::string, std::unique_ptr<Domain::ItemCategory>> categories;

    Json::Value categoriesJson = Helper::JsonHelper::loadJsonFile( itemsPath + "categories.json" );

    for ( const auto& categoryJson : categoriesJson[ "categories" ] ) {
        auto category = std::make_unique<Domain::ItemCategory>();
        category->setId( categoryJson[ "id" ].asString() );

        if ( category->id().empty() || categories.find( category->id() ) != categories.end() ) {
            std::cerr << "ItemFactory::createCategories [INVALID OR DUPLICATED CATEGORY] '" << category->id() << "'" << std::endl;
            continue;
        }

        if ( categoryJson.isMember( "skill" ) ) {
            const Domain::SkillType skill = Domain::SkillHelper::stringToType( categoryJson[ "skill" ].asString() );

            if ( skill == Domain::SkillType::UNKNOWN ) {
                std::cerr << "ItemFactory::createCategories [UNKNOWN SKILL] " << categoryJson[ "skill" ].asString() << " in category " << category->id() << std::endl;

            } else {
                category->setSkill( skill );
            }
        }

        category->setAttackSpeed( categoryJson.get( "attackSpeed", 0.0 ).asDouble() );
        category->setBlocks( categoryJson.get( "blocks", false ).asBool() );
        category->setUsable( categoryJson.get( "usable", false ).asBool() );

        const std::string idCategory = category->id();
        categories[ idCategory ] = std::move( category );
    }

    std::cout << "ItemFactory::createCategories Number of categories loaded: " << categories.size() << std::endl;

    return categories;
}

std::vector<Domain::EquipmentSlot> ItemFactory::createSlots( const std::string& itemsPath, const std::unordered_map<std::string, std::unique_ptr<Domain::ItemCategory>>& categories ) {
    std::cout << "ItemFactory::createSlots" << std::endl;

    std::vector<Domain::EquipmentSlot> slots;

    Json::Value slotsJson = Helper::JsonHelper::loadJsonFile( itemsPath + "slots.json" );

    for ( const auto& slotJson : slotsJson[ "slots" ] ) {
        Domain::EquipmentSlot slot;
        slot.setId( slotJson[ "id" ].asString() );
        slot.setName( slotJson[ "name" ].asString() );

        for ( const auto& categoryJson : slotJson[ "categories" ] ) {
            const std::string idCategory = categoryJson.asString();

            if ( categories.find( idCategory ) == categories.end() ) {
                std::cerr << "ItemFactory::createSlots [UNKNOWN CATEGORY] " << idCategory << " in slot " << slot.id() << std::endl;
                continue;
            }

            slot.addCategory( idCategory );
        }

        slots.push_back( slot );
    }

    std::cout << "ItemFactory::createSlots Number of slots loaded: " << slots.size() << std::endl;

    return slots;
}

std::unordered_map<std::string, std::unique_ptr<Domain::Item>> ItemFactory::createItems( const std::string& itemsPath, const std::unordered_map<std::string, std::unique_ptr<Domain::ItemCategory>>& categories ) {
    std::cout << "ItemFactory::createItems" << std::endl;

    std::unordered_map<std::string, std::unique_ptr<Domain::Item>> items;

    Json::Value itemsConfig = Helper::JsonHelper::loadJsonFile( itemsPath + "items.json" );

    for ( const auto& itemEntry : itemsConfig[ "items" ] ) {
        std::string itemFilePath = itemsPath + itemEntry.asString() + ".json";

        auto item = createItem( itemFilePath, categories );
        if ( item ) {
            items[ item->id() ] = std::move( item );

        } else {
            std::cerr << "Failed to load item: " << itemFilePath << std::endl;
        }
    }

    std::cout << "ItemFactory::createItems Number of items loaded: " << items.size() << std::endl;

    return items;
}

std::unique_ptr<Domain::Item> ItemFactory::createItem( const std::string& itemPath, const std::unordered_map<std::string, std::unique_ptr<Domain::ItemCategory>>& categories ) {
    std::cout << "ItemFactory::createItem: " << itemPath << std::endl;

    Json::Value itemJson = Helper::JsonHelper::loadJsonFile( itemPath );

    const std::string itemType = itemJson[ "type" ].asString();
    const std::string itemCategory = itemJson[ "category" ].asString();

    auto categoryIterator = categories.find( itemCategory );

    if ( itemType.empty() || categoryIterator == categories.end() ) {
        std::cerr << "ItemFactory::createItem [UNKNOWN CATEGORY OR EMPTY TYPE] type '" << itemType << "' category '" << itemCategory << "' in " << itemPath << std::endl;
        return nullptr;
    }

    auto item = std::make_unique<Domain::Item>();
    item->setId( itemJson[ "id" ].asString() );
    item->setType( itemType );
    item->setCategory( itemCategory );
    item->setCategoryDefinition( categoryIterator->second.get() );
    item->setName( itemJson[ "name" ].asString() );
    item->setDescription( itemJson[ "description" ].asString() );
    item->setPrice( itemJson[ "price" ].asInt() );

    item->setIcon( itemJson[ "icon" ].asString() );
    std::string baseDir = itemPath.substr( 0, itemPath.find_last_of( '/' ) + 1 );
    Commons::Singleton<Manager::ServerImageManager>::instance().loadImage( item->icon(), baseDir + item->icon() );

    // --- ItemBonus ---
    const auto& bonusJson = itemJson[ "bonus" ];
    if ( !bonusJson.isNull() ) {
        Domain::ItemBonus bonus;
        bonus.setType( Domain::SkillHelper::stringToType( bonusJson[ "skill" ].asString() ) );
        bonus.setValue( bonusJson[ "value" ].asDouble() );

        item->setBonus( bonus );
    }

    // --- ItemCombat ---
    const auto& combatJson = itemJson[ "combat" ];
    if ( !combatJson.isNull() ) {
        Domain::ItemCombat combat;
        combat.setAttack( combatJson[ "attack" ].asDouble() );
        combat.setDefense( combatJson[ "defense" ].asDouble() );
        item->setCombat( combat );
    }

    // --- ItemEffect ---
    const auto& effectJson = itemJson[ "effects" ];
    if ( !effectJson.isNull() ) {
        Domain::ItemEffect effect;
        effect.setHealth( effectJson[ "health" ].asDouble() );
        effect.setMana( effectJson[ "mana" ].asDouble() );
        effect.setStamina( effectJson[ "stamina" ].asDouble() );
        effect.setDuration( effectJson[ "duration" ].asDouble() );

        item->setEffect( effect );
    }

    return item;
}

} // namespace Manager
