#include "ServerConfigurationManager.h"

#include <iostream>

#include <Shared/Commons/Singleton.h>
#include <Shared/Helper/JsonHelper.h>

#include "Engine/Manager/Server/ServerImageManager.h"
#include "ServerConfigurationFactory.h"

namespace Manager {

ServerConfigurationManager::ServerConfigurationManager() :
    _server(),
    _characters(),
    _combat(),
    _economy() {
}

void ServerConfigurationManager::initialize( const std::string& configurationPath ) {
    std::cout << "ServerConfigurationManager::initialize" << std::endl;

    const Json::Value configurationJson = Helper::JsonHelper::loadJsonFile( configurationPath + "configuration.json" );

    _server = ServerConfigurationFactory::createServer( configurationJson );
    _characters = ServerConfigurationFactory::createCharacters( configurationJson );
    _combat = ServerConfigurationFactory::createCombat( configurationJson );
    _economy = ServerConfigurationFactory::createEconomy( configurationJson );

    auto& imageManager = Commons::Singleton<Manager::ServerImageManager>::instance();
    imageManager.loadImage( "logo", configurationPath + _server.logo() );
    imageManager.loadImage( "icon", configurationPath + _server.icon() );

    std::cout << "ServerConfigurationManager::initialize"
              << " [TICK_RATE] " << _server.tickRate()
              << " [BASE_EXPERIENCE] " << _characters.baseExperience()
              << " [GROWTH_RATE] " << _characters.growthRate()
              << std::endl;
}

const Domain::ServerConfiguration& ServerConfigurationManager::server() const {
    return _server;
}

const Domain::CharactersConfiguration& ServerConfigurationManager::characters() const {
    return _characters;
}

const Domain::CombatConfiguration& ServerConfigurationManager::combat() const {
    return _combat;
}

const Domain::EconomyConfiguration& ServerConfigurationManager::economy() const {
    return _economy;
}

} // namespace Manager
