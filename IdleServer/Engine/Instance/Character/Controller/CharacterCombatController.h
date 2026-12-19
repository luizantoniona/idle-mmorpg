#ifndef CHARACTERCOMBATCONTROLLER_H
#define CHARACTERCOMBATCONTROLLER_H

#include <Domain/Character/Character.h>
#include <Domain/Configuration/ServerConfiguration.h>

#include "CharacterController.h"

namespace Engine {

class CharacterCombatController : public CharacterController {
public:
    explicit CharacterCombatController( CharacterEventBus& eventBus, CharacterMessageSender& messageSender,
                                        Domain::Character& character,
                                        const Domain::ServerConfiguration& serverConfiguration );

    void onEnterWorld() override;
    void onLeaveWorld() override;

    void onTick() override;

    void handleMessage( MessageReceiverType type, const Json::Value& payload ) override;

private:
    // -- Message methods ---

    // --- EventBus methods ---
    void onCombatEnter( const CharacterEvent& event );
    void onCombatExit( const CharacterEvent& event );
    void onItemEquipped( const CharacterEvent& event );
    void onSkillLeveledUp( const CharacterEvent& event );

    void recomputeCombatAttributes();

private:
    Domain::Character& _character;
    Domain::CharacterCombat& _characterCombat;
    const Domain::ServerConfiguration& _serverConfiguration;
};

} // namespace Engine

#endif // CHARACTERCOMBATCONTROLLER_H
