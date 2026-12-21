#ifndef ACTIVITYHOTSPOT_H
#define ACTIVITYHOTSPOT_H

#include "HubHotspot.h"

namespace Domain {

class ActivityHotspot : public HubHotspot {
public:
    explicit ActivityHotspot( HotspotType type );

    ActionType actionType() const override;
    std::string screen() const override;
    MapPresenceEnum mapPresence() const override;
};

} // namespace Domain

#endif // ACTIVITYHOTSPOT_H
