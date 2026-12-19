#include "HubRequirement.h"

namespace Domain {

HubRequirement::HubRequirement() :
    _idHub( "" ),
    _stage( 0 ) {
}

std::string HubRequirement::idHub() const {
    return _idHub;
}

void HubRequirement::setIdHub( const std::string& idHub ) {
    _idHub = idHub;
}

int HubRequirement::stage() const {
    return _stage;
}

void HubRequirement::setStage( int stage ) {
    _stage = stage;
}

} // namespace Domain
