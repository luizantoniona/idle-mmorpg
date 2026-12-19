#include "CreatureFactory.h"

#include <iostream>

#include <Domain/Currency/CurrencyHelper.h>
#include <Engine/Manager/Item/ItemManager.h>
#include <Engine/Manager/Server/ServerConfigurationManager.h>
#include <Engine/Manager/Server/ServerImageManager.h>
#include <Shared/Commons/Singleton.h>
#include <Shared/Helper/JsonHelper.h>

namespace Manager {

std::unordered_map<std::string, std::unique_ptr<Domain::Creature>> CreatureFactory::createCreatures( const std::string& creaturesPath ) {
    std::cout << "CreatureFactory::createCreatures" << std::endl;

    std::unordered_map<std::string, std::unique_ptr<Domain::Creature>> creatures;

    Json::Value creaturesConfig = Helper::JsonHelper::loadJsonFile( creaturesPath + "creatures.json" );

    for ( const auto& typeEntry : creaturesConfig[ "types" ] ) {

        std::string type = typeEntry[ "type" ].asString();
        std::string typeDir = creaturesPath + "creatures/" + type + "/";

        for ( const auto& creatureId : typeEntry[ "creatures" ] ) {
            std::string id = creatureId.asString();
            std::string path = typeDir + id + ".json";

            std::unique_ptr<Domain::Creature> creature = createCreature( path );
            if ( creature ) {
                creature->setId( id );
                creature->setType( type );
                creatures[ id ] = std::move( creature );

            } else {
                std::cerr << "Failed to load creature: " << path << std::endl;
            }
        }
    }

    std::cout << "CreatureFactory::createCreatures Number of creatures loaded: " << creatures.size() << std::endl;

    return creatures;
}

std::unique_ptr<Domain::Creature> CreatureFactory::createCreature( const std::string& creaturePath ) {
    std::cout << "CreatureFactory::createCreature: " << creaturePath << std::endl;

    Json::Value creatureJson = Helper::JsonHelper::loadJsonFile( creaturePath );

    auto creature = std::make_unique<Domain::Creature>();
    creature->setName( creatureJson[ "name" ].asString() );
    creature->setDescription( creatureJson[ "description" ].asString() );
    creature->setExperience( creatureJson[ "experience" ].asInt() );

    creature->setIcon( creatureJson[ "icon" ].asString() );
    std::string baseDir = creaturePath.substr( 0, creaturePath.find_last_of( '/' ) + 1 );
    Commons::Singleton<Manager::ServerImageManager>::instance().loadImage( creature->icon(), baseDir + creature->icon() );

    // --- Creature Vital ---
    const Json::Value& vitalsJson = creatureJson[ "vitals" ];
    creature->vitals().setMaxHealth( vitalsJson[ "health" ].asDouble() );
    creature->vitals().setHealth( vitalsJson[ "health" ].asDouble() );
    creature->vitals().setMaxMana( vitalsJson[ "mana" ].asDouble() );
    creature->vitals().setMana( vitalsJson[ "mana" ].asDouble() );
    creature->vitals().setMaxStamina( vitalsJson[ "stamina" ].asDouble() );
    creature->vitals().setStamina( vitalsJson[ "stamina" ].asDouble() );

    // --- Creature Combat ---
    const Json::Value& combatJson = creatureJson[ "combat" ];
    creature->combat().setAttack( combatJson[ "attack" ].asDouble() );
    creature->combat().setDefense( combatJson[ "defense" ].asDouble() );
    creature->combat().setAttackCounter( 0 );
    creature->combat().setAttackSpeed( combatJson[ "speed" ].asDouble() );

    // --- Creature Loot ---
    for ( const auto& lootJson : creatureJson[ "loot" ] ) {
        Domain::CreatureLoot loot;

        if ( lootJson.isMember( "type" ) ) {
            loot.setCurrency( Domain::CurrencyHelper::stringToType( lootJson[ "type" ].asString() ) );

            if ( !Commons::Singleton<Manager::ServerConfigurationManager>::instance().economy().currencyByType( loot.currency() ) ) {
                std::cerr << "CreatureFactory::createCreature [UNKNOWN LOOT CURRENCY] " << lootJson[ "type" ].asString() << " in " << creaturePath << std::endl;
            }

        } else {
            loot.setId( lootJson[ "id" ].asString() );

            if ( !Commons::Singleton<Manager::ItemManager>::instance().itemById( loot.id() ) ) {
                std::cerr << "CreatureFactory::createCreature [UNKNOWN LOOT ITEM] " << loot.id() << " in " << creaturePath << std::endl;
            }
        }

        loot.setChance( lootJson[ "chance" ].asDouble() );
        loot.setMinAmount( lootJson[ "minAmount" ].asInt() );
        loot.setMaxAmount( lootJson[ "maxAmount" ].asInt() );

        creature->addLoot( loot );
    }

    return creature;
}

} // namespace Manager
