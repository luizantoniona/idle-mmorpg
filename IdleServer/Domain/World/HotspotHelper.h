#ifndef HOTSPOTHELPER_H
#define HOTSPOTHELPER_H

#include <string>

#include "HotspotType.h"

namespace Domain {

class HotspotHelper {
public:
    static HotspotType stringToType( const std::string& type );
    static std::string typeToString( HotspotType type );
};

} // namespace Domain

#endif // HOTSPOTHELPER_H
