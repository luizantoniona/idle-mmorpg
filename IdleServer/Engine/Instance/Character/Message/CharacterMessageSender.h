#ifndef CHARACTERMESSAGESENDER_H
#define CHARACTERMESSAGESENDER_H

#include <json/json.h>

#include <Engine/Message/MessageSenderType.h>

namespace Engine {

class CharacterMessageSender {
public:
    explicit CharacterMessageSender( const int idCharacter );

    void sendMessage( MessageSenderType type, const Json::Value& payload ) const;

private:
    int _idCharacter;
};

} // namespace Engine

#endif // CHARACTERMESSAGESENDER_H
