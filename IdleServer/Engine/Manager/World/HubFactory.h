#ifndef HUBFACTORY_H
#define HUBFACTORY_H

#include <memory>
#include <string>
#include <vector>

#include <json/json.h>

#include <Domain/World/Hub.h>

namespace Manager {

class HubFactory {
public:
    static std::unique_ptr<Domain::Hub> createHub( const std::string& worldPath, const std::string& idHub );

private:
    static std::vector<Domain::HubHotspot> createHotspots( const Json::Value& sceneJson, const Domain::Hub& hub );
};

} // namespace Manager

#endif // HUBFACTORY_H
