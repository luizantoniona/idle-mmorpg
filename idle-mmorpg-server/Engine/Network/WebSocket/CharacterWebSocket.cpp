#include "CharacterWebSocket.h"

#include <charconv>
#include <iostream>
#include <optional>
#include <system_error>

#include <Engine/Manager/World/WorldManager.h>
#include <Engine/Network/WebSocket/CharacterConnectionContext.h>
#include <Infrastructure/Network/CharacterConnectionRegistry.h>
#include <Infrastructure/Network/NetworkServer.h>
#include <Repository/Character/CharacterRepository.h>
#include <Shared/Commons/Singleton.h>

namespace {

std::optional<int> parseIdCharacter( const std::string& value ) {
    int idCharacter = 0;

    const char* first = value.data();
    const char* last = first + value.size();

    const std::from_chars_result result = std::from_chars( first, last, idCharacter );

    if ( result.ec != std::errc() || result.ptr != last || idCharacter <= 0 ) {
        return std::nullopt;
    }

    return idCharacter;
}

} // namespace

namespace Network {

void CharacterWebSocket::handleNewMessage( const drogon::WebSocketConnectionPtr& connection, std::string&& message, const drogon::WebSocketMessageType& type ) {
    auto contextPtr = connection->getContext<CharacterConnectionContext>();

    if ( !contextPtr ) {
        connection->send( R"({"error":"missing_context"})" );
        connection->shutdown();
        return;
    }

    _receiver.receive( contextPtr->sessionId(), message );
}

void CharacterWebSocket::handleNewConnection( const drogon::HttpRequestPtr& request, const drogon::WebSocketConnectionPtr& connection ) {
    std::cout << "CharacterWebSocket::handleNewConnection [PEER] " << connection->peerAddr().toIp() << std::endl;

    std::string sessionId;
    const auto token = request->getHeader( "Authorization" );
    const std::string prefix = "X-Session ";

    if ( !token.empty() && token.rfind( prefix, 0 ) == 0 ) {
        sessionId = token.substr( prefix.length() );

    } else {
        sessionId = request->getParameter( "sid" );
    }

    if ( sessionId.empty() ) {
        std::cout << "CharacterWebSocket::handleNewConnection [REJECTED] missing session" << std::endl;
        connection->send( R"({"error":"missing_session"})" );
        connection->shutdown();
        return;
    }

    const auto characterParam = request->getParameter( "character" );

    if ( characterParam.empty() ) {
        std::cout << "CharacterWebSocket::handleNewConnection [REJECTED] missing character" << std::endl;
        connection->send( R"({"error":"missing_character"})" );
        connection->shutdown();
        return;
    }

    const std::optional<int> parsedIdCharacter = parseIdCharacter( characterParam );

    if ( !parsedIdCharacter ) {
        std::cout << "CharacterWebSocket::handleNewConnection [REJECTED] invalid character param" << std::endl;
        connection->send( R"({"error":"invalid_character"})" );
        connection->shutdown();
        return;
    }

    const int idCharacter = *parsedIdCharacter;

    std::optional<NetworkSession> session = Commons::Singleton<NetworkServer>::instance().getSession( sessionId );

    if ( !session ) {
        std::cout << "CharacterWebSocket::handleNewConnection [REJECTED] invalid session [CHARACTER] " << idCharacter << std::endl;
        connection->send( R"({"error":"invalid_session"})" );
        connection->shutdown();
        return;
    }

    auto character = Repository::CharacterRepository().findByIdUserAndIdCharacter( session->idUser(), idCharacter );

    if ( !character ) {
        std::cout << "CharacterWebSocket::handleNewConnection [REJECTED] invalid character [USER] " << session->idUser() << " [CHARACTER] " << idCharacter << std::endl;
        connection->send( R"({"error":"invalid_character"})" );
        connection->shutdown();
        return;
    }

    auto& registry = Commons::Singleton<CharacterConnectionRegistry>::instance();

    if ( !registry.tryRegisterConnection( idCharacter, connection ) ) {
        std::cout << "CharacterWebSocket::handleNewConnection [REJECTED] character already online [CHARACTER] " << idCharacter << std::endl;
        connection->send( R"({"error":"character_already_online"})" );
        connection->shutdown();
        return;
    }

    connection->setContext( std::make_shared<CharacterConnectionContext>( sessionId, idCharacter ) );

    const int idUser = session->idUser();

    Commons::Singleton<Manager::WorldManager>::instance().addCharacter( sessionId, std::move( character ), [ connection, idUser, idCharacter ]( bool added ) {
        if ( added ) {
            std::cout << "CharacterWebSocket::handleNewConnection [ENTERED] [USER] " << idUser << " [CHARACTER] " << idCharacter << std::endl;
            return;
        }

        std::cout << "CharacterWebSocket::handleNewConnection [REJECTED] world refused [USER] " << idUser << " [CHARACTER] " << idCharacter << std::endl;

        Commons::Singleton<CharacterConnectionRegistry>::instance().unregisterConnection( idCharacter, connection );

        if ( connection->connected() ) {
            connection->send( R"({"error":"enter_world_failed"})" );
            connection->shutdown();
        }
    } );
}

void CharacterWebSocket::handleConnectionClosed( const drogon::WebSocketConnectionPtr& connection ) {
    std::cout << "CharacterWebSocket::handleConnectionClosed [PEER] " << connection->peerAddr().toIp() << std::endl;

    auto contextPtr = connection->getContext<CharacterConnectionContext>();

    if ( !contextPtr ) {
        return;
    }

    Commons::Singleton<Manager::WorldManager>::instance().removeCharacter( contextPtr->sessionId(), contextPtr->idCharacter() );

    Commons::Singleton<CharacterConnectionRegistry>::instance().unregisterConnection( contextPtr->idCharacter(), connection );

    std::cout << "CharacterWebSocket::handleConnectionClosed [LEFT] [CHARACTER] " << contextPtr->idCharacter() << std::endl;
}

} // namespace Network
