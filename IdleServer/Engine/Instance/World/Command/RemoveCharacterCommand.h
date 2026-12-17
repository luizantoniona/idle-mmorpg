#ifndef REMOVECHARACTERCOMMAND_H
#define REMOVECHARACTERCOMMAND_H

#include <string>

#include "WorldCommand.h"

namespace Engine {

class RemoveCharacterCommand : public WorldCommand {
public:
    RemoveCharacterCommand( const std::string& sessionId, const int idCharacter );

    void execute( WorldInstance& world ) override;

private:
    std::string _sessionId;
    int _idCharacter;
};

} // namespace Engine

#endif // REMOVECHARACTERCOMMAND_H
