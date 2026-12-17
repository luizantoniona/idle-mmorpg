#ifndef CHARACTERACTIONSCONTROLLER_H
#define CHARACTERACTIONSCONTROLLER_H

#include <Domain/Character/Character.h>
#include <Engine/Manager/Action/ActionManager.h>
#include <Engine/Manager/Server/ServerConfigurationManager.h>

#include "CharacterController.h"

namespace Engine {

class CharacterActionsController : public CharacterController {
public:
    explicit CharacterActionsController( CharacterEventBus& eventBus, CharacterMessageSender& messageSender,
                                         Domain::Character& character,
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
    void onStageLevelChanged();

    void executeCurrentAction();

    void executeTraining( const Domain::CharacterActionOption& option );

    std::vector<Domain::SkillType> combatSkill( Domain::Character* character );

    int durationInTicks( const Domain::CharacterActionOption& option ) const;

    void executeGathering( const Domain::CharacterActionOption& option, Domain::SkillType skill );
private:
    Domain::Character& _character;
    Domain::CharacterActions& _characterActions;
    Manager::ActionManager& _actionManager;
    Manager::ServerConfigurationManager& _configurationManager;
};

} // namespace Engine

#endif // CHARACTERACTIONSCONTROLLER_H
