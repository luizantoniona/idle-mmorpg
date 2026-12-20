#ifndef HUBECONOMYCONTROLLER_H
#define HUBECONOMYCONTROLLER_H

#include <map>
#include <string>
#include <vector>

#include <json/json.h>

#include <Domain/Item/Item.h>
#include <Domain/World/HubCost.h>
#include <Domain/World/HubStock.h>
#include <Domain/World/HubTreasury.h>
#include <Domain/World/MerchantHotspot.h>
#include <Domain/World/World.h>
#include <Engine/Instance/Character/CharacterInstance.h>

namespace Engine {

class HubEconomyController {
public:
    explicit HubEconomyController( Domain::World* world );

    void depositCosts( const std::string& idHub, const std::vector<Domain::HubCost>& costs );

    void openMerchant( CharacterInstance* characterInstance, const Json::Value& payload );
    void buyItem( CharacterInstance* characterInstance, const Json::Value& payload );
    void sellItem( CharacterInstance* characterInstance, const Json::Value& payload );

    void save();

private:
    void seedTreasuries();

    int buyPrice( const Domain::Item& item ) const;
    Json::Value merchantJson( const Domain::Hub& hub, const Domain::MerchantHotspot& merchant ) const;
    void sendMerchant( CharacterInstance* characterInstance, const Domain::Hub& hub, const Domain::MerchantHotspot& merchant ) const;

private:
    Domain::World* _world;
    std::map<std::string, Domain::HubTreasury> _treasuries;
    std::map<std::string, Domain::HubStock> _stocks;
};

} // namespace Engine

#endif // HUBECONOMYCONTROLLER_H
