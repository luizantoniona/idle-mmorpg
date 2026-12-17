#include "RemoveCharacterCommand.h"

#include <Engine/Instance/World/WorldInstance.h>

namespace Engine {

RemoveCharacterCommand::RemoveCharacterCommand( const std::string& sessionId, const int idCharacter ) :
    _sessionId( sessionId ),
    _idCharacter( idCharacter ) {
}

void RemoveCharacterCommand::execute( WorldInstance& world ) {
    world.removeCharacter( _sessionId, _idCharacter );
}

} // namespace Engine
