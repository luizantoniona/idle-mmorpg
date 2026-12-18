#ifndef SERVERCONFIGURATIONMANAGER_H
#define SERVERCONFIGURATIONMANAGER_H

#include <string>
#include <utility>
#include <vector>

#include <Domain/Currency/Currency.h>
#include <Domain/World/HubCost.h>

namespace Manager {

struct VitalRate {
    int health;
    int mana;
    int stamina;
};

class ServerConfigurationManager {
public:
    ServerConfigurationManager();

    void initialize( const std::string& configurationPath );

    const VitalRate& vitalsRate() const;

    // TODO: Create separated structs for general configurations
    int tickRate() const;
    int threadPool() const;

    double baseExperience() const;
    double growthRate() const;

    double combatRestSeconds() const;

    const std::vector<Domain::Currency>& currencies() const;
    const Domain::Currency* currencyByType( Domain::CurrencyTypeEnum type ) const;
    const Domain::Currency& baseCurrency() const;

    const Domain::HubCost& appearanceEditCost() const;

    const std::string& newCharacterHub() const;
    const std::vector<std::string>& newCharacterEquipment() const;
    const std::vector<std::pair<std::string, int>>& newCharacterItems() const;

private:
    VitalRate _vitalsRate;

    std::vector<Domain::Currency> _currencies;

    Domain::HubCost _appearanceEditCost;

    std::string _newCharacterHub;
    std::vector<std::string> _newCharacterEquipment;
    std::vector<std::pair<std::string, int>> _newCharacterItems;

    // TODO: Create separated structs for general configurations
    int _tickRate;
    int _threadPool;

    double _baseExperience;
    double _growthRate;
    double _combatRestSeconds;
};

} // namespace Manager

#endif // SERVERCONFIGURATIONMANAGER_H
