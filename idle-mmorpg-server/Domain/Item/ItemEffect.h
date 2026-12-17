#ifndef ITEMEFFECT_H
#define ITEMEFFECT_H

#include <json/json.h>

namespace Domain {

class ItemEffect {
public:
    ItemEffect();

    Json::Value toJson() const;

    double health() const;
    void setHealth( double health );

    double mana() const;
    void setMana( double mana );

    double stamina() const;
    void setStamina( double stamina );

    double duration() const;
    void setDuration( double duration );

private:
    double _health;
    double _mana;
    double _stamina;
    double _duration;
};

} // namespace Domain

#endif // ITEMEFFECT_H
