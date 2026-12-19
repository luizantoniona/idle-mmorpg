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
    static void createMapPosition( const Json::Value& mapJson, Domain::Hub& hub );
    static void createScene( const std::string& worldPath, const Json::Value& sceneJson, Domain::Hub& hub );
    static std::vector<std::string> createStock( const Json::Value& stockJson, const Domain::HubHotspot& hotspot, const Domain::Hub& hub );
    static std::vector<Domain::HubHotspot> createHotspots( const std::string& worldPath, const Json::Value& sceneJson, const Domain::Hub& hub, std::size_t& hubArtBytes );

    static std::string loadArt( const std::string& worldPath, const std::string& folder, const std::string& imageType, const std::string& artPath, const std::string& hubId, std::size_t& hubArtBytes );
};

} // namespace Manager

#endif // HUBFACTORY_H
