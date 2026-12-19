#ifndef CHARACTERSCONFIGURATION_H
#define CHARACTERSCONFIGURATION_H

#include <string>
#include <utility>
#include <vector>

namespace Domain {

class CharactersConfiguration {
public:
    CharactersConfiguration();

    const std::string& startHub() const;
    void setStartHub( const std::string& startHub );

    const std::vector<std::string>& startEquipment() const;
    void addStartEquipment( const std::string& idItem );

    const std::vector<std::pair<std::string, int>>& startItems() const;
    void addStartItem( const std::string& idItem, int amount );

    double baseExperience() const;
    void setBaseExperience( double baseExperience );

    double growthRate() const;
    void setGrowthRate( double growthRate );

    int healthPerLevel() const;
    void setHealthPerLevel( int healthPerLevel );

    int manaPerLevel() const;
    void setManaPerLevel( int manaPerLevel );

    int staminaPerLevel() const;
    void setStaminaPerLevel( int staminaPerLevel );

private:
    std::string _startHub;
    std::vector<std::string> _startEquipment;
    std::vector<std::pair<std::string, int>> _startItems;
    double _baseExperience;
    double _growthRate;
    int _healthPerLevel;
    int _manaPerLevel;
    int _staminaPerLevel;
};

} // namespace Domain

#endif // CHARACTERSCONFIGURATION_H
