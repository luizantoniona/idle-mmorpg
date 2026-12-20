#ifndef SCREENHOTSPOT_H
#define SCREENHOTSPOT_H

#include "HubHotspot.h"

namespace Domain {

class ScreenHotspot : public HubHotspot {
public:
    explicit ScreenHotspot( HotspotType type );

    std::string screen() const override;
    MapPresenceEnum mapPresence() const override;
};

} // namespace Domain

#endif // SCREENHOTSPOT_H
