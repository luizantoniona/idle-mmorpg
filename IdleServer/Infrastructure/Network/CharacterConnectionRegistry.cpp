#include "CharacterConnectionRegistry.h"

namespace Network {

CharacterConnectionRegistry::CharacterConnectionRegistry() :
    _mutex(),
    _connections() {
}

bool CharacterConnectionRegistry::tryRegisterConnection( const int idCharacter, const drogon::WebSocketConnectionPtr& connection ) {
    std::lock_guard<std::mutex> lock( _mutex );

    auto iterator = _connections.find( idCharacter );

    if ( iterator != _connections.end() && iterator->second && iterator->second->connected() ) {
        return false;
    }

    _connections[ idCharacter ] = connection;
    return true;
}

void CharacterConnectionRegistry::unregisterConnection( const int idCharacter, const drogon::WebSocketConnectionPtr& connection ) {
    std::lock_guard<std::mutex> lock( _mutex );

    auto iterator = _connections.find( idCharacter );

    if ( iterator != _connections.end() && iterator->second == connection ) {
        _connections.erase( iterator );
    }
}

drogon::WebSocketConnectionPtr CharacterConnectionRegistry::connection( const int idCharacter ) const {
    std::lock_guard<std::mutex> lock( _mutex );

    auto iterator = _connections.find( idCharacter );
    return iterator != _connections.end() ? iterator->second : nullptr;
}

bool CharacterConnectionRegistry::send( const int idCharacter, const std::string& message ) const {
    drogon::WebSocketConnectionPtr characterConnection = connection( idCharacter );

    if ( !characterConnection || !characterConnection->connected() ) {
        return false;
    }

    characterConnection->send( message );
    return true;
}

} // namespace Network
