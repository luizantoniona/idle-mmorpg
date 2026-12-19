#ifndef CHARACTERREPOSITORY_H
#define CHARACTERREPOSITORY_H

#include <memory>
#include <vector>

#include <Domain/Character/Character.h>
#include <Repository/Repository.h>

namespace Repository {

class CharacterRepository : public Repository {
public:
    explicit CharacterRepository();

    int createCharacter( const int idUser, const std::string& dsName, const std::string& idHub, const Domain::CharacterAppearance& appearance, Domain::CharacterEquipment& equipment, Domain::CharacterInventory& inventory );
    bool updateCharacter( Domain::Character character );
    bool deleteCharacter( int idCharacter );

    std::vector<std::unique_ptr<Domain::Character>> findAllByIdUser( const int idUser );

    std::unique_ptr<Domain::Character> findByIdUserAndIdCharacter( const int idUser, const int idCharacter );

private:
    std::unique_ptr<Domain::Character> loadCharacter( const int idUser, const int idCharacter );

    bool updateCurrentHub( int idCharacter, const std::string& idHub );
    bool updateAppearance( int idCharacter, const Domain::CharacterAppearance& appearance );
};

} // namespace Repository

#endif // CHARACTERREPOSITORY_H
