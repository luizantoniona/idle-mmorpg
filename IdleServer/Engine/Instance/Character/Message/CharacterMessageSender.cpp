#include "CharacterMessageSender.h"

#include <Engine/Message/MessageHelper.h>
#include <Infrastructure/Network/CharacterConnectionRegistry.h>
#include <Shared/Commons/Singleton.h>

namespace Engine {

CharacterMessageSender::CharacterMessageSender( const int idCharacter ) :
    _idCharacter( idCharacter ) {
}

void CharacterMessageSender::sendMessage( MessageSenderType type, const Json::Value& payload ) const {
    Json::Value message;
    message[ "type" ] = MessageHelper::typeToString( type );
    message[ "payload" ] = payload;

    static Json::StreamWriterBuilder writer;
    const std::string serialized = Json::writeString( writer, message );

    Commons::Singleton<Network::CharacterConnectionRegistry>::instance().send( _idCharacter, serialized );
}

} // namespace Engine
