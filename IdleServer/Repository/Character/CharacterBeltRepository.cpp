#include "CharacterBeltRepository.h"

#include <Infrastructure/Database/Query.h>

namespace Repository {

CharacterBeltRepository::CharacterBeltRepository() :
    Repository() {
}

bool CharacterBeltRepository::updateBelt( int idCharacter, const Domain::CharacterBelt& belt ) {
    const std::string deleteSql = R"SQL(
        DELETE FROM character_belt
        WHERE id_character = ?
    )SQL";

    Database::Query deleteQuery( _db, deleteSql );
    deleteQuery.bindInt( 1, idCharacter );

    if ( !deleteQuery.exec() ) {
        return false;
    }

    const std::string insertSql = R"SQL(
        INSERT INTO character_belt (id_character, nr_slot, id_item)
        VALUES (?, ?, ?)
    )SQL";

    for ( int slot = 0; slot < belt.size(); ++slot ) {
        if ( belt.item( slot ).empty() ) {
            continue;
        }

        Database::Query insertQuery( _db, insertSql );
        insertQuery.bindInt( 1, idCharacter );
        insertQuery.bindInt( 2, slot );
        insertQuery.bindText( 3, belt.item( slot ) );

        if ( !insertQuery.exec() ) {
            return false;
        }
    }

    return true;
}

std::unique_ptr<Domain::CharacterBelt> CharacterBeltRepository::findByCharacterId( int idCharacter ) {
    const std::string sql = R"SQL(
        SELECT nr_slot, id_item
        FROM character_belt
        WHERE id_character = ?
    )SQL";

    Database::Query query( _db, sql );
    query.bindInt( 1, idCharacter );

    auto belt = std::make_unique<Domain::CharacterBelt>();

    while ( query.step() ) {
        belt->setItem( query.getColumnInt( 0 ), query.getColumnText( 1 ) );
    }

    return belt;
}

} // namespace Repository
