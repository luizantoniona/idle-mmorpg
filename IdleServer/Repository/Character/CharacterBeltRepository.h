#ifndef CHARACTERBELTREPOSITORY_H
#define CHARACTERBELTREPOSITORY_H

#include <memory>

#include <Domain/Character/CharacterBelt.h>
#include <Repository/Repository.h>

namespace Repository {

class CharacterBeltRepository : public Repository {
public:
    explicit CharacterBeltRepository();

    bool updateBelt( int idCharacter, const Domain::CharacterBelt& belt );

    std::unique_ptr<Domain::CharacterBelt> findByCharacterId( int idCharacter );
};

} // namespace Repository

#endif // CHARACTERBELTREPOSITORY_H
