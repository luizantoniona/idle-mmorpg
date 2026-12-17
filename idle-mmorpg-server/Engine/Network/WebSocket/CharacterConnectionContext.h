#ifndef CHARACTERCONNECTIONCONTEXT_H
#define CHARACTERCONNECTIONCONTEXT_H

#include <string>

namespace Network {

class CharacterConnectionContext {
public:
    CharacterConnectionContext();
    CharacterConnectionContext( const std::string& sessionId, const int idCharacter );

    std::string sessionId() const;
    void setSessionId( const std::string& sessionId );

    int idCharacter() const;
    void setIdCharacter( const int idCharacter );

private:
    std::string _sessionId;
    int _idCharacter;
};

} // namespace Network

#endif // CHARACTERCONNECTIONCONTEXT_H
