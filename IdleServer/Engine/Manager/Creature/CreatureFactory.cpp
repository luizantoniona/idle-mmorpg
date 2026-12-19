#include "CreatureFactory.h"

#include <iostream>
#include <set>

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

    for ( const auto& raceEntry : creaturesConfig[ "races" ] ) {

        std::string race = raceEntry[ "race" ].asString();
        std::string raceDir = creaturesPath + "creatures/" + race + "/";

        for ( const auto& creatureId : raceEntry[ "creatures" ] ) {
            std::string id = creatureId.asString();
            std::string path = raceDir + id + "/" + id + ".json";

            std::unique_ptr<Domain::Creature> creature = createCreature( id, path );
            if ( creature ) {
                creature->setId( id );
                creature->setRace( race );
                creatures[ id ] = std::move( creature );

            } else {
                std::cerr << "Failed to load creature: " << path << std::endl;
            }
        }
    }

    std::cout << "CreatureFactory::createCreatures Number of creatures loaded: " << creatures.size() << std::endl;

    return creatures;
}

std::unique_ptr<Domain::Creature> CreatureFactory::createCreature( const std::string& id, const std::string& creaturePath ) {
    std::cout << "CreatureFactory::createCreature: " << creaturePath << std::endl;

    Json::Value creatureJson = Helper::JsonHelper::loadJsonFile( creaturePath );

    auto creature = std::make_unique<Domain::Creature>();
    creature->setId( id );
    creature->setName( creatureJson[ "name" ].asString() );
    creature->setDescription( creatureJson[ "description" ].asString() );
    creature->setExperience( creatureJson[ "experience" ].asInt() );

    creature->setSize( creatureJson[ "size" ].asString() );
    if ( !isValidSize( creature->size() ) ) {
        std::cerr << "CreatureFactory::createCreature [INVALID SIZE] '" << creature->size() << "' in " << creaturePath << std::endl;
        return nullptr;
    }

    std::string baseDir = creaturePath.substr( 0, creaturePath.find_last_of( '/' ) + 1 );
    if ( !createArt( *creature, creatureJson[ "art" ], baseDir ) ) {
        std::cerr << "CreatureFactory::createCreature [INVALID ART] in " << creaturePath << std::endl;
        return nullptr;
    }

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

bool CreatureFactory::createArt( Domain::Creature& creature, const Json::Value& artJson, const std::string& baseDir ) {
    const Json::Value& viewBoxJson = artJson[ "viewBox" ];
    const Json::Value& layersJson = artJson[ "layers" ];

    if ( !viewBoxJson.isArray() || viewBoxJson.size() != 4 || !layersJson.isArray() || layersJson.empty() ) {
        return false;
    }

    for ( const auto& value : viewBoxJson ) {
        if ( !value.isNumeric() ) {
            return false;
        }
    }

    creature.art().setViewBox( viewBoxJson[ 0 ].asDouble(), viewBoxJson[ 1 ].asDouble(), viewBoxJson[ 2 ].asDouble(), viewBoxJson[ 3 ].asDouble() );

    auto& imageManager = Commons::Singleton<Manager::ServerImageManager>::instance();

    for ( const auto& layerJson : layersJson ) {
        const std::string layerId = layerJson[ "id" ].asString();
        const std::string file = layerJson[ "file" ].asString();
        const std::string idImage = "creature-" + creature.id() + "-" + layerId;

        if ( layerId.empty() || !imageManager.loadImage( idImage, baseDir + file ) ) {
            std::cerr << "CreatureFactory::createArt [MISSING ART] layer '" << layerId << "' file '" << file << "'" << std::endl;
            return false;
        }

        creature.art().addLayer( Domain::CreatureArtLayer( layerId, idImage ) );
    }

    return true;
}

bool CreatureFactory::isValidSize( const std::string& size ) {
    static const std::set<std::string> SIZES = { "tiny", "small", "medium", "large", "huge" };

    return SIZES.count( size ) > 0;
}

} // namespace Manager
