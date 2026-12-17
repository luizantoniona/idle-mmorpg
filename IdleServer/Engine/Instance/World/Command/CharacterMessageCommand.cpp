#include "CharacterMessageCommand.h"

#include <Engine/Instance/World/WorldInstance.h>

namespace Engine {

CharacterMessageCommand::CharacterMessageCommand( const std::string& sessionId, const MessageReceiverType type, const Json::Value& payload ) :
    _sessionId( sessionId ),
    _payload( payload ),
    _type( type ) {
}

void CharacterMessageCommand::execute( WorldInstance& world ) {
    world.handleMessage( _sessionId, _type, _payload );
}

} // namespace Engine
