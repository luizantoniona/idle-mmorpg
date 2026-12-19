#ifndef HOTSPOTHELPER_H
#define HOTSPOTHELPER_H

#include <string>

#include <Domain/Action/ActionType.h>

#include "HotspotType.h"

namespace Domain {

class HotspotHelper {
public:
    static HotspotType stringToType( const std::string& type );
    static std::string typeToString( HotspotType type );

    static ActionType actionType( HotspotType type );
    static std::string screen( HotspotType type );
    static bool isActivity( HotspotType type );
    static bool isMapFeature( HotspotType type );
};

} // namespace Domain

#endif // HOTSPOTHELPER_H
