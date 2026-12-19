#ifndef COMBATCONFIGURATION_H
#define COMBATCONFIGURATION_H

namespace Domain {

class CombatConfiguration {
public:
    CombatConfiguration();

    double restSeconds() const;
    void setRestSeconds( double restSeconds );

private:
    double _restSeconds;
};

} // namespace Domain

#endif // COMBATCONFIGURATION_H
