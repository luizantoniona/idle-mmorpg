#ifndef CHARACTERBELTCONTROLLER_H
#define CHARACTERBELTCONTROLLER_H

#include <Domain/Character/Character.h>
#include <Domain/Configuration/CharactersConfiguration.h>
#include <Domain/Configuration/ServerConfiguration.h>
#include <Engine/Manager/Item/ItemManager.h>

#include "CharacterController.h"

namespace Engine {

class CharacterBeltController : public CharacterController {
public:
    explicit CharacterBeltController( CharacterEventBus& eventBus, CharacterMessageSender& messageSender,
                                      Domain::Character& character,
                                      Manager::ItemManager& itemManager,
                                      const Domain::CharactersConfiguration& charactersConfiguration,
                                      const Domain::ServerConfiguration& serverConfiguration );

    void onEnterWorld() override;
    void onLeaveWorld() override;

    void onTick() override;

    void handleMessage( MessageReceiverType type, const Json::Value& payload ) override;

private:
    // -- Message methods ---
    void handleSet( const Json::Value& payload );
    void handleUse( const Json::Value& payload );

    const Domain::Item* usableItem( const std::string& idItem ) const;
    int cooldownInTicks() const;

    void sendBelt();

private:
    Domain::CharacterBelt& _belt;
    Domain::CharacterInventory& _inventory;
    Manager::ItemManager& _itemManager;
    const Domain::CharactersConfiguration& _charactersConfiguration;
    const int _tickRate;
};

} // namespace Engine

#endif // CHARACTERBELTCONTROLLER_H
