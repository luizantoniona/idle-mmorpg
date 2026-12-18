#include "ServerConfigurationManager.h"

#include <algorithm>
#include <iostream>

#include <Shared/Commons/Singleton.h>
#include <Shared/Helper/JsonHelper.h>

#include "Engine/Manager/Server/ServerImageManager.h"

namespace Manager {

ServerConfigurationManager::ServerConfigurationManager() :
    _vitalsRate{ 10, 10, 10 },
    _appearanceEditCost(),
    _newCharacterHub( "" ),
    _newCharacterEquipment(),
    _newCharacterItems(),
    _tickRate( 20 ),
    _threadPool( 4 ),
    _baseExperience( 0.00 ),
    _growthRate( 0.00 ),
    _combatRestSeconds( 5.0 ) {
}

void ServerConfigurationManager::initialize( const std::string& configurationPath ) {
    std::cout << "ServerConfigurationManager::initialize" << std::endl;

    Json::Value configurationJson = Helper::JsonHelper::loadJsonFile( configurationPath + "configuration.json" );

    // --- Vitals Rate ---
    _vitalsRate.health = configurationJson[ "rates" ][ "levelUp" ][ "health" ].asInt();
    _vitalsRate.mana = configurationJson[ "rates" ][ "levelUp" ][ "mana" ].asInt();
    _vitalsRate.stamina = configurationJson[ "rates" ][ "levelUp" ][ "stamina" ].asInt();

    // --- Server Images ---
    const std::string logoFile = configurationJson[ "server" ][ "logo" ].asString();
    const std::string iconFile = configurationJson[ "server" ].get( "icon", logoFile ).asString();

    auto& imageManager = Commons::Singleton<Manager::ServerImageManager>::instance();
    imageManager.loadImage( "logo", configurationPath + logoFile );
    imageManager.loadImage( "icon", configurationPath + iconFile );

    // --- New Character ---
    const Json::Value& newCharacterJson = configurationJson[ "newCharacter" ];
    _newCharacterHub = newCharacterJson[ "hub" ].asString();

    for ( const Json::Value& equipmentJson : newCharacterJson[ "equipment" ] ) {
        _newCharacterEquipment.push_back( equipmentJson.asString() );
    }

    for ( const Json::Value& itemJson : newCharacterJson[ "items" ] ) {
        const int amount = itemJson.get( "amount", 1 ).asInt();

        if ( itemJson[ "id" ].asString().empty() || amount < 1 ) {
            std::cerr << "ServerConfigurationManager::initialize [INVALID STARTING ITEM] '" << itemJson[ "id" ].asString() << "' (needs an id and an amount of at least 1)" << std::endl;
            continue;
        }

        _newCharacterItems.push_back( std::make_pair( itemJson[ "id" ].asString(), amount ) );
    }

    // --- Appearance Edit Cost ---
    const Json::Value& editCostJson = configurationJson[ "rates" ][ "appearance" ][ "editCost" ];
    _appearanceEditCost.setId( editCostJson.get( "id", "" ).asString() );
    _appearanceEditCost.setAmount( ( std::max )( 0, editCostJson.get( "amount", 0 ).asInt() ) );

    if ( _appearanceEditCost.id().empty() || _appearanceEditCost.amount() == 0 ) {
        std::cerr << "ServerConfigurationManager::initialize [APPEARANCE EDIT IS FREE] rates.appearance.editCost needs an id and an amount above 0" << std::endl;
    }

    // TODO: Create separated structs for general configurations
    _tickRate = configurationJson[ "server" ].get( "tickRate", 20 ).asInt();
    _baseExperience = configurationJson[ "rates" ][ "progression" ][ "baseExperience" ].asDouble();
    _growthRate = configurationJson[ "rates" ][ "progression" ][ "growthRate" ].asDouble();
    _combatRestSeconds = configurationJson[ "rates" ][ "combat" ].get( "restSeconds", 5.0 ).asDouble();

    std::cout << "ServerConfigurationManager::initialize"
              << " [TICK_RATE] " << _tickRate
              << " [BASE_EXPERIENCE] " << _baseExperience
              << " [GROWTH_RATE] " << _growthRate
              << std::endl;
}

const VitalRate& ServerConfigurationManager::vitalsRate() const {
    return _vitalsRate;
}

// TODO: Create separated structs for general configurations
int ServerConfigurationManager::tickRate() const {
    return _tickRate;
}

int ServerConfigurationManager::threadPool() const {
    return _threadPool;
}

double ServerConfigurationManager::baseExperience() const {
    return _baseExperience;
}

double ServerConfigurationManager::growthRate() const {
    return _growthRate;
}

double ServerConfigurationManager::combatRestSeconds() const {
    return _combatRestSeconds;
}

const Domain::HubCost& ServerConfigurationManager::appearanceEditCost() const {
    return _appearanceEditCost;
}

const std::string& ServerConfigurationManager::newCharacterHub() const {
    return _newCharacterHub;
}

const std::vector<std::string>& ServerConfigurationManager::newCharacterEquipment() const {
    return _newCharacterEquipment;
}

const std::vector<std::pair<std::string, int>>& ServerConfigurationManager::newCharacterItems() const {
    return _newCharacterItems;
}

} // namespace Manager
