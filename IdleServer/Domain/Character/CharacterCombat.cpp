#include "CharacterCombat.h"

namespace Domain {

CharacterCombat::CharacterCombat() :
    _isInCombat( false ),
    _isFighting( false ),
    _autoRepeat( false ),
    _attack( 0.0 ),
    _defense( 0.0 ),
    _attackBonus( 0.0 ),
    _defenseBonus( 0.0 ),
    _attackInterval( 1.0 ),
    _attackCounter( 0 ),
    _attackDuration( 1000 ) {
}

Json::Value CharacterCombat::toJson() {
    Json::Value values;
    values[ "inCombat" ] = _isInCombat;
    values[ "autoRepeat" ] = _autoRepeat;
    values[ "attack" ] = _attack;
    values[ "defense" ] = _defense;
    values[ "attackBonus" ] = _attackBonus;
    values[ "defenseBonus" ] = _defenseBonus;
    values[ "attackInterval" ] = _attackInterval;
    values[ "attackCounter" ] = _attackCounter;
    values[ "attackDuration" ] = _attackDuration;

    Json::Value combatJson;
    combatJson[ "combat" ] = values;
    return combatJson;
}

bool CharacterCombat::isInCombat() const {
    return _isInCombat;
}

void CharacterCombat::setIsInCombat( bool isInCombat ) {
    _isInCombat = isInCombat;
}

bool CharacterCombat::isFighting() const {
    return _isFighting;
}

void CharacterCombat::setIsFighting( bool isFighting ) {
    _isFighting = isFighting;
}

bool CharacterCombat::autoRepeat() const {
    return _autoRepeat;
}

void CharacterCombat::setAutoRepeat( bool autoRepeat ) {
    _autoRepeat = autoRepeat;
}

double CharacterCombat::attack() const {
    return _attack;
}

void CharacterCombat::setAttack( double attack ) {
    _attack = attack;
}

double CharacterCombat::defense() const {
    return _defense;
}

void CharacterCombat::setDefense( double defense ) {
    _defense = defense;
}

double CharacterCombat::attackBonus() const {
    return _attackBonus;
}

void CharacterCombat::setAttackBonus( double attackBonus ) {
    _attackBonus = attackBonus;
}

double CharacterCombat::defenseBonus() const {
    return _defenseBonus;
}

void CharacterCombat::setDefenseBonus( double defenseBonus ) {
    _defenseBonus = defenseBonus;
}

double CharacterCombat::attackInterval() const {
    return _attackInterval;
}

void CharacterCombat::setAttackInterval( double attackInterval ) {
    _attackInterval = attackInterval;
}

int CharacterCombat::attackCounter() const {
    return _attackCounter;
}

void CharacterCombat::setAttackCounter( int attackCounter ) {
    _attackCounter = attackCounter;
}

int CharacterCombat::attackDuration() const {
    return _attackDuration;
}

void CharacterCombat::setAttackDuration( int attackDuration ) {
    _attackDuration = attackDuration;
}

void CharacterCombat::clearAttributes() {
    _attack = 0.0;
    _defense = 0.0;
    _attackBonus = 0.0;
    _defenseBonus = 0.0;
    _attackInterval = 1.0;
    _attackCounter = 0;
    _attackDuration = 1000;
}

} // namespace Domain
