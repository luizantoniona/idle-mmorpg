#ifndef CHARACTERHUBREPOSITORY_H
#define CHARACTERHUBREPOSITORY_H

#include <map>
#include <string>

#include <Domain/Character/CharacterStage.h>
#include <Repository/Repository.h>

namespace Repository {

class CharacterHubRepository : public Repository {
public:
    CharacterHubRepository();

    bool createHub( int idCharacter, const std::string& idHub, bool unlocked );
    bool updateHubs( int idCharacter, const std::map<std::string, Domain::CharacterStage>& hubs );

    std::map<std::string, Domain::CharacterStage> findAllByCharacterId( int idCharacter );

private:
    bool saveHub( int idCharacter, const std::string& idHub, const Domain::CharacterStage& stage );
    bool saveObjectives( int idCharacter, const std::string& idHub, const Domain::CharacterStage& stage );
};

} // namespace Repository

#endif // CHARACTERHUBREPOSITORY_H
