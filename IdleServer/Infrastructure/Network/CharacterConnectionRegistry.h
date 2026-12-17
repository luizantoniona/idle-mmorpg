#ifndef CHARACTERCONNECTIONREGISTRY_H
#define CHARACTERCONNECTIONREGISTRY_H

#include <mutex>
#include <string>
#include <unordered_map>

#include <drogon/WebSocketConnection.h>

namespace Network {

class CharacterConnectionRegistry {
public:
    CharacterConnectionRegistry();

    bool tryRegisterConnection( const int idCharacter, const drogon::WebSocketConnectionPtr& connection );
    void unregisterConnection( const int idCharacter, const drogon::WebSocketConnectionPtr& connection );

    drogon::WebSocketConnectionPtr connection( const int idCharacter ) const;

    bool send( const int idCharacter, const std::string& message ) const;

private:
    mutable std::mutex _mutex;
    std::unordered_map<int, drogon::WebSocketConnectionPtr> _connections;
};

} // namespace Network

#endif // CHARACTERCONNECTIONREGISTRY_H
