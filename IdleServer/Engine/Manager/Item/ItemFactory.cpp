#include "ItemFactory.h"

#include <algorithm>
#include <iostream>
#include <map>
#include <vector>

#include <Domain/Skill/SkillHelper.h>
#include <Engine/Manager/Server/ServerImageManager.h>
#include <Engine/Manager/Skill/SkillFactory.h>
#include <Engine/Manager/Spell/SpellFactory.h>
#include <Shared/Commons/Singleton.h>
#include <Shared/Helper/JsonHelper.h>

namespace Manager {

namespace {

const std::map<std::string, std::vector<std::string>> SLOT_LAYERS = {
    { "HELMET", { "helmet" } },
    { "ARMOR", { "torso", "arms" } },
    { "LEG", { "legs" } },
    { "BOOT", { "boots" } },
    { "WEAPON", { "weapon" } },
    { "OFFHAND", { "offhand" } },
};

std::map<std::string, std::string> loadWornLayers( const Json::Value& layersJson, const Domain::Item& item, const std::string& baseDir ) {
    std::map<std::string, std::string> layers;

    const auto slotLayers = SLOT_LAYERS.find( item.categoryDefinition()->slot() );
    auto& imageManager = Commons::Singleton<Manager::ServerImageManager>::instance();

    for ( const std::string& layer : layersJson.getMemberNames() ) {
        if ( slotLayers == SLOT_LAYERS.end() || std::find( slotLayers->second.begin(), slotLayers->second.end(), layer ) == slotLayers->second.end() ) {
            std::cerr << "ItemFactory::createItem [UNKNOWN LAYER] item '" << item.id() << "' has no layer '" << layer << "' for its slot" << std::endl;
            continue;
        }

        const std::string idImage = "item-" + item.id() + "-" + layer;

        if ( !imageManager.loadImage( idImage, baseDir + layersJson[ layer ].asString() ) ) {
            std::cerr << "ItemFactory::createItem [MISSING ART] item '" << item.id() << "' layer '" << layer << "'" << std::endl;
            continue;
        }

        layers[ layer ] = idImage;
    }

    return layers;
}

} // namespace

void ItemFactory::createTypes( const std::string& itemsPath, CategoryMap& categories, ItemMap& items, MasteryMap& masteries, SpellMap& spells ) {
    std::cout << "ItemFactory::createTypes" << std::endl;

    Json::Value indexJson = Helper::JsonHelper::loadJsonFile( itemsPath + "items.json" );

    for ( const auto& typeEntry : indexJson[ "types" ] ) {
        createType( itemsPath + typeEntry.asString() + ".json", categories, items, masteries, spells );
    }

    std::cout << "ItemFactory::createTypes Number of types: " << categories.size() << " [ITEMS] " << items.size() << " [MASTERIES] " << masteries.size() << " [SPELLS] " << spells.size() << std::endl;
}

void ItemFactory::createType( const std::string& typePath, CategoryMap& categories, ItemMap& items, MasteryMap& masteries, SpellMap& spells ) {
    std::cout << "ItemFactory::createType: " << typePath << std::endl;

    Json::Value typeJson = Helper::JsonHelper::loadJsonFile( typePath );

    const std::string idType = typeJson[ "id" ].asString();

    if ( idType.empty() || categories.find( idType ) != categories.end() ) {
        std::cerr << "ItemFactory::createType [INVALID OR DUPLICATED TYPE] '" << idType << "' in " << typePath << std::endl;
        return;
    }

    auto category = std::make_unique<Domain::ItemCategory>();
    category->setId( idType );
    category->setSlot( typeJson.get( "slot", "" ).asString() );
    category->setAttackSpeed( typeJson.get( "attackSpeed", 0.0 ).asDouble() );
    category->setBlocks( typeJson.get( "blocks", false ).asBool() );
    category->setUsable( typeJson.get( "usable", false ).asBool() );

    if ( typeJson.isMember( "mastery" ) ) {
        auto mastery = SkillFactory::createSkill( typeJson[ "mastery" ], typePath );

        if ( !mastery ) {
            std::cerr << "ItemFactory::createType [INVALID MASTERY] in type " << idType << std::endl;

        } else if ( masteries.find( mastery->type() ) != masteries.end() ) {
            std::cerr << "ItemFactory::createType [DUPLICATED MASTERY] " << Domain::SkillHelper::typeToString( mastery->type() ) << " in type " << idType << std::endl;

        } else {
            category->setSkill( mastery->type() );
            masteries[ mastery->type() ] = std::move( mastery );
        }
    }

    const Domain::ItemCategory& categoryRef = *category;
    categories[ idType ] = std::move( category );

    const std::string baseDir = typePath.substr( 0, typePath.find_last_of( '/' ) + 1 );

    for ( const Json::Value& spellJson : typeJson[ "spells" ] ) {
        if ( categoryRef.skill() == Domain::SkillType::UNKNOWN ) {
            std::cerr << "ItemFactory::createType [SPELL WITHOUT MASTERY] type " << idType << " declares spells but has no valid mastery" << std::endl;
            break;
        }

        auto spell = SpellFactory::createSpell( spellJson, categoryRef.skill(), baseDir );

        if ( !spell ) {
            continue;
        }

        if ( spells.find( spell->id() ) != spells.end() ) {
            std::cerr << "ItemFactory::createType [DUPLICATED SPELL] " << spell->id() << " in type " << idType << std::endl;
            continue;
        }

        const std::string idSpell = spell->id();
        spells[ idSpell ] = std::move( spell );
    }

    for ( const Json::Value& itemJson : typeJson[ "items" ] ) {
        auto item = createItem( itemJson, categoryRef, baseDir, typePath );

        if ( !item ) {
            continue;
        }

        if ( items.find( item->id() ) != items.end() ) {
            std::cerr << "ItemFactory::createType [DUPLICATED ITEM] " << item->id() << " in type " << idType << std::endl;
            continue;
        }

        const std::string idItem = item->id();
        items[ idItem ] = std::move( item );
    }
}

std::vector<Domain::EquipmentSlot> ItemFactory::createSlots( const std::string& itemsPath, const CategoryMap& categories ) {
    std::cout << "ItemFactory::createSlots" << std::endl;

    std::vector<Domain::EquipmentSlot> slots;

    Json::Value slotsJson = Helper::JsonHelper::loadJsonFile( itemsPath + "slots.json" );

    for ( const auto& slotJson : slotsJson[ "slots" ] ) {
        Domain::EquipmentSlot slot;
        slot.setId( slotJson[ "id" ].asString() );
        slot.setName( slotJson[ "name" ].asString() );

        slots.push_back( slot );
    }

    for ( const auto& [ idCategory, category ] : categories ) {
        if ( category->slot().empty() ) {
            continue;
        }

        bool found = false;

        for ( auto& slot : slots ) {
            if ( slot.id() == category->slot() ) {
                slot.addCategory( idCategory );
                found = true;
            }
        }

        if ( !found ) {
            std::cerr << "ItemFactory::createSlots [UNKNOWN SLOT] '" << category->slot() << "' in type " << idCategory << std::endl;
        }
    }

    std::cout << "ItemFactory::createSlots Number of slots loaded: " << slots.size() << std::endl;

    return slots;
}

std::unique_ptr<Domain::Item> ItemFactory::createItem( const Json::Value& itemJson, const Domain::ItemCategory& category, const std::string& baseDir, const std::string& typePath ) {
    if ( itemJson[ "id" ].asString().empty() ) {
        std::cerr << "ItemFactory::createItem [ITEM WITHOUT ID] in " << typePath << std::endl;
        return nullptr;
    }

    auto item = std::make_unique<Domain::Item>();
    item->setId( itemJson[ "id" ].asString() );
    item->setType( category.id() );
    item->setCategory( category.id() );
    item->setCategoryDefinition( &category );
    item->setName( itemJson[ "name" ].asString() );
    item->setDescription( itemJson[ "description" ].asString() );
    item->setPrice( itemJson[ "price" ].asInt() );
    item->setAttackSpeed( itemJson.get( "attackSpeed", 0.0 ).asDouble() );

    item->setIcon( itemJson[ "icon" ].asString() );
    Commons::Singleton<Manager::ServerImageManager>::instance().loadImage( item->icon(), baseDir + item->icon() );

    item->setLayers( loadWornLayers( itemJson[ "layers" ], *item, baseDir ) );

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
