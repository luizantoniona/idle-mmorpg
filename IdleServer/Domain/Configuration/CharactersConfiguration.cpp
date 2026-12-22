#include "CharactersConfiguration.h"

namespace Domain {

CharactersConfiguration::CharactersConfiguration() :
    _startHub( "" ),
    _startEquipment(),
    _startItems(),
    _baseExperience( 0.0 ),
    _growthRate( 0.0 ),
    _beltCooldownSeconds( 5.0 ),
    _healthPerLevel( 10 ),
    _manaPerLevel( 10 ),
    _staminaPerLevel( 10 ),
    _beltSlots( 3 ) {
}

const std::string& CharactersConfiguration::startHub() const {
    return _startHub;
}

void CharactersConfiguration::setStartHub( const std::string& startHub ) {
    _startHub = startHub;
}

const std::vector<std::string>& CharactersConfiguration::startEquipment() const {
    return _startEquipment;
}

void CharactersConfiguration::addStartEquipment( const std::string& idItem ) {
    _startEquipment.push_back( idItem );
}

const std::vector<std::pair<std::string, int>>& CharactersConfiguration::startItems() const {
    return _startItems;
}

void CharactersConfiguration::addStartItem( const std::string& idItem, int amount ) {
    _startItems.push_back( std::make_pair( idItem, amount ) );
}

double CharactersConfiguration::baseExperience() const {
    return _baseExperience;
}

void CharactersConfiguration::setBaseExperience( double baseExperience ) {
    _baseExperience = baseExperience;
}

double CharactersConfiguration::growthRate() const {
    return _growthRate;
}

void CharactersConfiguration::setGrowthRate( double growthRate ) {
    _growthRate = growthRate;
}

int CharactersConfiguration::healthPerLevel() const {
    return _healthPerLevel;
}

void CharactersConfiguration::setHealthPerLevel( int healthPerLevel ) {
    _healthPerLevel = healthPerLevel;
}

int CharactersConfiguration::manaPerLevel() const {
    return _manaPerLevel;
}

void CharactersConfiguration::setManaPerLevel( int manaPerLevel ) {
    _manaPerLevel = manaPerLevel;
}

int CharactersConfiguration::staminaPerLevel() const {
    return _staminaPerLevel;
}

void CharactersConfiguration::setStaminaPerLevel( int staminaPerLevel ) {
    _staminaPerLevel = staminaPerLevel;
}

int CharactersConfiguration::beltSlots() const {
    return _beltSlots;
}

void CharactersConfiguration::setBeltSlots( int beltSlots ) {
    _beltSlots = beltSlots;
}

double CharactersConfiguration::beltCooldownSeconds() const {
    return _beltCooldownSeconds;
}

void CharactersConfiguration::setBeltCooldownSeconds( double beltCooldownSeconds ) {
    _beltCooldownSeconds = beltCooldownSeconds;
}

} // namespace Domain
