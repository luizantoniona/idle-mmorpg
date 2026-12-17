#ifndef CHARACTERACTIONSCONTROLLER_H
#define CHARACTERACTIONSCONTROLLER_H

#include <Domain/Character/Character.h>
#include <Domain/World/World.h>
#include <Engine/Manager/Action/ActionManager.h>
#include <Engine/Manager/Server/ServerConfigurationManager.h>

#include "CharacterController.h"

namespace Engine {

class CharacterActionsController : public CharacterController {
public:
    explicit CharacterActionsController( CharacterEventBus& eventBus, CharacterMessageSender& messageSender,
                                         Domain::Character& character,
                                         Domain::World& world,
                                         Manager::ActionManager& actionManager,
                                         Manager::ServerConfigurationManager& configurationManager );

    void onEnterWorld() override;
    void onLeaveWorld() override;

    void onTick() override;

    void handleMessage( MessageReceiverType type, const Json::Value& payload ) override;

private:
    // -- Message methods ---
    void handleActionSet( const Json::Value& payload );

    // --- EventBus methods ---
    void refreshActions();
    void addIdleAction();
    void stopUnavailableAction();

    int actionSkillLevel( Domain::ActionType type );

    void executeCurrentAction();

    void executeTraining( const Domain::CharacterActionOption& option );
    void executeGathering( const Domain::CharacterActionOption& option, Domain::SkillType skill );

    std::vector<Domain::SkillType> combatSkill( Domain::Character* character );

    int durationInTicks( const Domain::CharacterActionOption& option ) const;

private:
    Domain::Character& _character;
    Domain::World& _world;
    Domain::CharacterActions& _characterActions;
    Manager::ActionManager& _actionManager;
    Manager::ServerConfigurationManager& _configurationManager;
};

} // namespace Engine

#endif // CHARACTERACTIONSCONTROLLER_H
