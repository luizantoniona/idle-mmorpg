#include "CombatConfiguration.h"

namespace Domain {

CombatConfiguration::CombatConfiguration() :
    _restSeconds( 5.0 ) {
}

double CombatConfiguration::restSeconds() const {
    return _restSeconds;
}

void CombatConfiguration::setRestSeconds( double restSeconds ) {
    _restSeconds = restSeconds;
}

} // namespace Domain
