#include "CharacterWalletRepository.h"

#include <Infrastructure/Database/Query.h>

namespace Repository {

CharacterWalletRepository::CharacterWalletRepository() :
    Repository() {
}

bool CharacterWalletRepository::updateWallet( int idCharacter, const Domain::CharacterWallet& wallet ) {
    const std::string sql = R"SQL(
        INSERT INTO character_currency (
            id_character,
            id_currency,
            amount
        ) VALUES (?, ?, ?)
        ON CONFLICT (id_character, id_currency) DO UPDATE SET
            amount = excluded.amount
    )SQL";

    bool success = true;

    for ( const auto& [ idCurrency, amount ] : wallet.balances() ) {
        Database::Query query( _db, sql );
        query.bindInt( 1, idCharacter );
        query.bindText( 2, idCurrency );
        query.bindInt( 3, amount );
        success &= query.exec();
    }

    return success;
}

std::unique_ptr<Domain::CharacterWallet> CharacterWalletRepository::findByCharacterId( int idCharacter ) {
    const std::string sql = R"SQL(
        SELECT id_currency, amount
        FROM character_currency
        WHERE id_character = ?
    )SQL";
    Database::Query query( _db, sql );
    query.bindInt( 1, idCharacter );

    auto wallet = std::make_unique<Domain::CharacterWallet>();

    while ( query.step() ) {
        wallet->setBalance( query.getColumnText( 0 ), query.getColumnInt( 1 ) );
    }

    return wallet;
}

} // namespace Repository
