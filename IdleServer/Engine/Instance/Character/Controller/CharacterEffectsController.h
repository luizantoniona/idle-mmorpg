#ifndef CHARACTEREFFECTSCONTROLLER_H
#define CHARACTEREFFECTSCONTROLLER_H

#include <Domain/Character/Character.h>
#include <Domain/Configuration/ServerConfiguration.h>
#include <Engine/Manager/Item/ItemManager.h>

#include "CharacterController.h"

namespace Engine {

class CharacterEffectsController : public CharacterController {
public:
    explicit CharacterEffectsController( CharacterEventBus& eventBus, CharacterMessageSender& messageSender,
                                         Domain::Character& character,
                                         Manager::ItemManager& itemManager,
                                         const Domain::ServerConfiguration& serverConfiguration );

    void onEnterWorld() override;
    void onLeaveWorld() override;

    void onTick() override;

private:
    // -- Message methods ---

    // --- EventBus methods ---
    void onApplyEffect( const CharacterEvent& event );

private:
    Domain::CharacterEffects& _characterEffects;
    Manager::ItemManager& _itemManager;

    int _tickRate;
};

} // namespace Engine

#endif // CHARACTEREFFECTSCONTROLLER_H
