#ifndef CHARACTERMESSAGECOMMAND_H
#define CHARACTERMESSAGECOMMAND_H

#include <string>

#include <json/json.h>

#include <Engine/Message/MessageReceiverType.h>

#include "WorldCommand.h"

namespace Engine {

class CharacterMessageCommand : public WorldCommand {
public:
    CharacterMessageCommand( const std::string& sessionId, const MessageReceiverType type, const Json::Value& payload );

    void execute( WorldInstance& world ) override;

private:
    std::string _sessionId;
    Json::Value _payload;
    MessageReceiverType _type;
};

} // namespace Engine

#endif // CHARACTERMESSAGECOMMAND_H
