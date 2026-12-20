#ifndef MERCHANTHOTSPOT_H
#define MERCHANTHOTSPOT_H

#include <string>
#include <vector>

#include "HubHotspot.h"

namespace Domain {

class MerchantHotspot : public HubHotspot {
public:
    MerchantHotspot();

    std::string screen() const override;
    MapPresenceEnum mapPresence() const override;

    const std::vector<std::string>& stock() const;
    void setStock( const std::vector<std::string>& stock );
    bool sells( const std::string& idItem ) const;

private:
    std::vector<std::string> _stock;
};

} // namespace Domain

#endif // MERCHANTHOTSPOT_H
