#ifndef SERVERCONFIGURATIONFACTORY_H
#define SERVERCONFIGURATIONFACTORY_H

#include <json/json.h>

#include <Domain/Configuration/CharactersConfiguration.h>
#include <Domain/Configuration/CombatConfiguration.h>
#include <Domain/Configuration/EconomyConfiguration.h>
#include <Domain/Configuration/ServerConfiguration.h>

namespace Manager {

class ServerConfigurationFactory {
public:
    static Domain::ServerConfiguration createServer( const Json::Value& configurationJson );
    static Domain::CharactersConfiguration createCharacters( const Json::Value& configurationJson );
    static Domain::CombatConfiguration createCombat( const Json::Value& configurationJson );
    static Domain::EconomyConfiguration createEconomy( const Json::Value& configurationJson );
};

} // namespace Manager

#endif // SERVERCONFIGURATIONFACTORY_H
