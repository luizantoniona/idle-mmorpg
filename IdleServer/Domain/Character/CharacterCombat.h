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

    int _attackCounter;
    int _attackDuration;
};

} // namespace Domain

#endif // CHARACTERCOMBAT_H
