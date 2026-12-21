#ifndef HUBFACTORY_H
#define HUBFACTORY_H

#include <memory>
#include <string>
#include <vector>

#include <json/json.h>

#include <Domain/World/Hub.h>
#include <Domain/World/MerchantHotspot.h>

namespace Manager {

class HubFactory {
public:
    static std::unique_ptr<Domain::Hub> createHub( const std::string& worldPath, const std::string& idHub, int mapWidth, int mapHeight );

private:
    static void createMapPosition( const Json::Value& mapJson, int mapWidth, int mapHeight, Domain::Hub& hub );
    static void createScene( const std::string& worldPath, const Json::Value& sceneJson, Domain::Hub& hub );
    static std::vector<Domain::HubSceneLayer> createSceneLayers( const std::string& worldPath, const Json::Value& layersJson, const Domain::Hub& hub, std::size_t& hubArtBytes );
    static std::vector<std::string> createStock( const Json::Value& stockJson, const Domain::MerchantHotspot& hotspot, const Domain::Hub& hub );
    static std::unique_ptr<Domain::HubHotspot> createHotspot( Domain::HotspotType type );
    static void createHotspotArt( const std::string& worldPath, const Json::Value& hotspotJson, const Domain::Hub& hub, Domain::HubHotspot& hotspot, std::size_t& hubArtBytes );
    static void createHotspotScreenArt( const std::string& worldPath, const Json::Value& hotspotJson, const Domain::Hub& hub, Domain::HubHotspot& hotspot, std::size_t& hubArtBytes );
    static void checkHotspotAction( const Domain::HubHotspot& hotspot, const Domain::Hub& hub );
    static std::vector<std::unique_ptr<Domain::HubHotspot>> createHotspots( const std::string& worldPath, const Json::Value& sceneJson, const Domain::Hub& hub, std::size_t& hubArtBytes );

    static std::string loadArt( const std::string& worldPath, const Domain::Hub& hub, bool background, const std::string& artPath, std::size_t& hubArtBytes );
};

} // namespace Manager

#endif // HUBFACTORY_H
