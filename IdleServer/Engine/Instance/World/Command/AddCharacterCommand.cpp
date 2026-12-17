#include "AddCharacterCommand.h"

#include <Engine/Instance/World/WorldInstance.h>

namespace Engine {

AddCharacterCommand::AddCharacterCommand( const std::string& sessionId, std::unique_ptr<CharacterInstance> characterInstance, std::function<void( bool )> onResult ) :
    _sessionId( sessionId ),
    _characterInstance( std::move( characterInstance ) ),
    _onResult( std::move( onResult ) ) {
}

void AddCharacterCommand::execute( WorldInstance& world ) {
    const bool added = world.addCharacter( _sessionId, std::move( _characterInstance ) );

    if ( _onResult ) {
        _onResult( added );
    }
}

} // namespace Engine
