#ifndef SALONHOTSPOT_H
#define SALONHOTSPOT_H

#include "HubHotspot.h"

namespace Domain {

class SalonHotspot : public HubHotspot {
public:
    SalonHotspot();

    std::string screen() const override;
    MapPresenceEnum mapPresence() const override;
};

} // namespace Domain

#endif // SALONHOTSPOT_H
