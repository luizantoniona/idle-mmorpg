#ifndef SERVERCONFIGURATIONMANAGER_H
#define SERVERCONFIGURATIONMANAGER_H

#include <string>

#include <Domain/Configuration/CharactersConfiguration.h>
#include <Domain/Configuration/CombatConfiguration.h>
#include <Domain/Configuration/EconomyConfiguration.h>
#include <Domain/Configuration/ServerConfiguration.h>

namespace Manager {

class ServerConfigurationManager {
public:
    ServerConfigurationManager();

    void initialize( const std::string& configurationPath );

    const Domain::ServerConfiguration& server() const;
    const Domain::CharactersConfiguration& characters() const;
    const Domain::CombatConfiguration& combat() const;
    const Domain::EconomyConfiguration& economy() const;

private:
    Domain::ServerConfiguration _server;
    Domain::CharactersConfiguration _characters;
    Domain::CombatConfiguration _combat;
    Domain::EconomyConfiguration _economy;
};

} // namespace Manager

#endif // SERVERCONFIGURATIONMANAGER_H
