#include "CharacterConnectionContext.h"

namespace Network {

CharacterConnectionContext::CharacterConnectionContext() :
    _sessionId(),
    _idCharacter( 0 ) {
}

CharacterConnectionContext::CharacterConnectionContext( const std::string& sessionId, const int idCharacter ) :
    _sessionId( sessionId ),
    _idCharacter( idCharacter ) {
}

std::string CharacterConnectionContext::sessionId() const {
    return _sessionId;
}

void CharacterConnectionContext::setSessionId( const std::string& sessionId ) {
    _sessionId = sessionId;
}

int CharacterConnectionContext::idCharacter() const {
    return _idCharacter;
}

void CharacterConnectionContext::setIdCharacter( const int idCharacter ) {
    _idCharacter = idCharacter;
}

} // namespace Network
