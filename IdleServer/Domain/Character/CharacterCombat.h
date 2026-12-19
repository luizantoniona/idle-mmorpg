#ifndef CHARACTERCOMBAT_H
#define CHARACTERCOMBAT_H

#include <json/json.h>

namespace Domain {

class CharacterCombat {
public:
    CharacterCombat();

    Json::Value toJson();

    bool isInCombat() const;
    void setIsInCombat( bool isInCombat );

    bool isFighting() const;
    void setIsFighting( bool isFighting );

    bool autoRepeat() const;
    void setAutoRepeat( bool autoRepeat );

    double attack() const;
    void setAttack( double attack );

    double defense() const;
    void setDefense( double defense );

    double attackBonus() const;
    void setAttackBonus( double attackBonus );

    double defenseBonus() const;
    void setDefenseBonus( double defenseBonus );

    double attackInterval() const;
    void setAttackInterval( double attackInterval );

    int attackCounter() const;
    void setAttackCounter( int attackCounter );

    int attackDuration() const;
    void setAttackDuration( int attackDuration );

    void clearAttributes();

private:
    bool _isInCombat;
    bool _isFighting;
    bool _autoRepeat;

    double _attack;
    double _defense;
    double _attackBonus;
    double _defenseBonus;
    double _attackInterval;

    int _attackCounter;
    int _attackDuration;
};

} // namespace Domain

#endif // CHARACTERCOMBAT_H
