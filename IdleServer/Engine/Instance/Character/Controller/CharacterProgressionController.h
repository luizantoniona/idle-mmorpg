#ifndef CHARACTERPROGRESSIONCONTROLLER_H
#define CHARACTERPROGRESSIONCONTROLLER_H

#include <Domain/Character/Character.h>
#include <Domain/Configuration/CharactersConfiguration.h>

#include "CharacterController.h"

namespace Engine {

class CharacterProgressionController : public CharacterController {
public:
    explicit CharacterProgressionController( CharacterEventBus& eventBus, CharacterMessageSender& messageSender,
                                             Domain::Character& character,
                                             const Domain::CharactersConfiguration& charactersConfiguration );

    void onEnterWorld() override;
    void onLeaveWorld() override;

    void onTick() override;

private:
    // -- Message methods ---

    // --- EventBus methods ---
    void onProgressionExperienceGained( const CharacterEvent& event );

    void applyLevelUp();

private:
    Domain::CharacterProgression& _characterProgression;
    const Domain::CharactersConfiguration& _charactersConfiguration;
};

} // namespace Engine

#endif // CHARACTERPROGRESSIONCONTROLLER_H
