#ifndef ADDCHARACTERCOMMAND_H
#define ADDCHARACTERCOMMAND_H

#include <functional>
#include <memory>
#include <string>

#include <Engine/Instance/Character/CharacterInstance.h>

#include "WorldCommand.h"

namespace Engine {

class AddCharacterCommand : public WorldCommand {
public:
    AddCharacterCommand( const std::string& sessionId, std::unique_ptr<CharacterInstance> characterInstance, std::function<void( bool )> onResult );

    void execute( WorldInstance& world ) override;

private:
    std::string _sessionId;
    std::unique_ptr<CharacterInstance> _characterInstance;
    std::function<void( bool )> _onResult;
};

} // namespace Engine

#endif // ADDCHARACTERCOMMAND_H
