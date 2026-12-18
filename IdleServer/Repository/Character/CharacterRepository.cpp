#include "CharacterRepository.h"

#include <exception>
#include <iostream>

#include <Infrastructure/Database/Query.h>
#include <Infrastructure/Database/Transaction.h>

#include "CharacterEquipmentRepository.h"
#include "CharacterHubRepository.h"
#include "CharacterInventoryRepository.h"
#include "CharacterProgressionRepository.h"
#include "CharacterSkillsRepository.h"
#include "CharacterSpellsRepository.h"
#include "CharacterVitalsRepository.h"
#include "CharacterWalletRepository.h"

namespace Repository {

namespace {
Domain::CharacterAppearance appearanceFromRow( Database::Query& query, int firstColumn ) {
    Domain::CharacterAppearance appearance;
    appearance.setBody( query.getColumnText( firstColumn ) );
    appearance.setSkinTone( query.getColumnText( firstColumn + 1 ) );
    appearance.setHair( query.getColumnText( firstColumn + 2 ) );
    appearance.setHairColor( query.getColumnText( firstColumn + 3 ) );
    return appearance;
}
} // namespace

CharacterRepository::CharacterRepository() :
    Repository() {
}

int CharacterRepository::createCharacter( const int idUser, const std::string& dsName, const std::string& idHub, const Domain::CharacterAppearance& appearance, Domain::CharacterEquipment& equipment, Domain::CharacterInventory& inventory ) {
    Database::Transaction transaction( _db );

    if ( !transaction.valid() ) {
        return 0;
    }

    const std::string sql = R"SQL(
        INSERT INTO character (
            id_user,
            ds_name,
            id_hub,
            id_body,
            id_skin_tone,
            id_hair,
            id_hair_color
        ) VALUES (?, ?, ?, ?, ?, ?, ?)
    )SQL";
    Database::Query query( _db, sql );

    query.bindInt( 1, idUser );
    query.bindText( 2, dsName );
    query.bindText( 3, idHub );
    query.bindText( 4, appearance.body() );
    query.bindText( 5, appearance.skinTone() );
    query.bindText( 6, appearance.hair() );
    query.bindText( 7, appearance.hairColor() );

    if ( !query.exec() ) {
        return 0;
    }

    int idCharacter = static_cast<int>( sqlite3_last_insert_rowid( _db ) );

    bool success = true;

    success &= CharacterEquipmentRepository().createEquipment( idCharacter );
    success &= CharacterEquipmentRepository().updateEquipment( idCharacter, equipment );
    success &= CharacterInventoryRepository().createInventory( idCharacter );
    success &= CharacterInventoryRepository().updateInventory( idCharacter, inventory );
    success &= CharacterProgressionRepository().createProgression( idCharacter );
    success &= CharacterSkillsRepository().createSkills( idCharacter );
    success &= CharacterSpellsRepository().createSpells( idCharacter );
    success &= CharacterHubRepository().createHub( idCharacter, idHub, true );
    success &= CharacterVitalsRepository().createVitals( idCharacter );
    success &= CharacterWalletRepository().createWallet( idCharacter );

    if ( !success ) {
        return 0;
    }

    return transaction.commit() ? idCharacter : 0;
}

bool CharacterRepository::updateCharacter( Domain::Character character ) {
    const int idCharacter = character.idCharacter();

    Database::Transaction transaction( _db );

    if ( !transaction.valid() ) {
        return false;
    }

    bool success = true;

    try {
        success &= CharacterEquipmentRepository().updateEquipment( idCharacter, character.equipment() );
        success &= CharacterInventoryRepository().updateInventory( idCharacter, character.inventory() );
        success &= CharacterProgressionRepository().updateProgression( idCharacter, character.progression() );
        success &= CharacterSkillsRepository().updateSkills( idCharacter, character.skills() );
        success &= CharacterSpellsRepository().updateSpells( idCharacter, character.spells() );
        success &= updateCurrentHub( idCharacter, character.idHub() );
        success &= updateAppearance( idCharacter, character.appearance() );
        success &= CharacterHubRepository().updateHubs( idCharacter, character.hubs() );
        success &= CharacterVitalsRepository().updateVitals( idCharacter, character.vitals() );
        success &= CharacterWalletRepository().updateWallet( idCharacter, character.wallet() );

    } catch ( const std::exception& exception ) {
        std::cerr << "CharacterRepository::updateCharacter [SQL ERROR] character " << idCharacter << " was NOT saved: " << exception.what() << std::endl;
        return false;
    }

    if ( !success ) {
        return false;
    }

    return transaction.commit();
}

bool CharacterRepository::deleteCharacter( int idCharacter ) {
    const std::string sql = R"SQL(
        DELETE FROM character
        WHERE id_character = ?
    )SQL";

    Database::Query query( _db, sql );
    query.bindInt( 1, idCharacter );

    return query.exec();
}

std::vector<std::unique_ptr<Domain::Character>> CharacterRepository::findAllByIdUser( const int idUser ) {
    const std::string sql = R"SQL(
        SELECT
            id_character,
            id_user,
            ds_name,
            id_hub,
            id_body,
            id_skin_tone,
            id_hair,
            id_hair_color
        FROM character
        WHERE id_user = ?
    )SQL";
    Database::Query query( _db, sql );

    query.bindInt( 1, idUser );

    std::vector<std::unique_ptr<Domain::Character>> characters;

    while ( query.step() ) {
        auto character = std::make_unique<Domain::Character>();
        character->setIdCharacter( query.getColumnInt( 0 ) );
        character->setIdUser( query.getColumnInt( 1 ) );
        character->setName( query.getColumnText( 2 ) );
        character->setIdHub( query.getColumnText( 3 ) );
        character->setAppearance( appearanceFromRow( query, 4 ) );

        auto progression = CharacterProgressionRepository().findByCharacterId( character->idCharacter() );
        if ( progression ) {
            character->setProgression( *progression );
        }

        character->setHubs( CharacterHubRepository().findAllByCharacterId( character->idCharacter() ) );

        auto vitals = CharacterVitalsRepository().findByCharacterId( character->idCharacter() );
        if ( vitals ) {
            character->setVitals( *vitals );
        }

        characters.push_back( std::move( character ) );
    }

    return characters;
}

std::unique_ptr<Domain::Character> CharacterRepository::findByIdUserAndIdCharacter( const int idUser, const int idCharacter ) {
    try {
        return loadCharacter( idUser, idCharacter );

    } catch ( const std::exception& exception ) {
        std::cerr << "CharacterRepository::findByIdUserAndIdCharacter [SQL ERROR] character " << idCharacter << " could not be loaded: " << exception.what() << std::endl;
        return nullptr;
    }
}

std::unique_ptr<Domain::Character> CharacterRepository::loadCharacter( const int idUser, const int idCharacter ) {
    const std::string sql = R"SQL(
        SELECT
            id_character,
            id_user,
            ds_name,
            id_hub,
            id_body,
            id_skin_tone,
            id_hair,
            id_hair_color
        FROM character
        WHERE id_user = ? AND id_character = ?
    )SQL";
    Database::Query query( _db, sql );

    query.bindInt( 1, idUser );
    query.bindInt( 2, idCharacter );

    if ( query.step() ) {
        auto character = std::make_unique<Domain::Character>();
        character->setIdCharacter( query.getColumnInt( 0 ) );
        character->setIdUser( query.getColumnInt( 1 ) );
        character->setName( query.getColumnText( 2 ) );
        character->setIdHub( query.getColumnText( 3 ) );
        character->setAppearance( appearanceFromRow( query, 4 ) );

        auto equipment = CharacterEquipmentRepository().findByCharacterId( character->idCharacter() );
        if ( equipment ) {
            character->setEquipment( *equipment );
        }

        auto inventory = CharacterInventoryRepository().findByCharacterId( character->idCharacter() );
        if ( inventory ) {
            character->setInventory( *inventory );
        }

        auto progression = CharacterProgressionRepository().findByCharacterId( character->idCharacter() );
        if ( progression ) {
            character->setProgression( *progression );
        }

        auto skills = CharacterSkillsRepository().findByCharacterId( character->idCharacter() );
        if ( skills ) {
            character->setSkills( *skills );
        }

        auto spells = CharacterSpellsRepository().findByCharacterId( character->idCharacter() );
        if ( spells ) {
            character->setSpells( *spells );
        }

        character->setHubs( CharacterHubRepository().findAllByCharacterId( character->idCharacter() ) );

        auto vitals = CharacterVitalsRepository().findByCharacterId( character->idCharacter() );
        if ( vitals ) {
            character->setVitals( *vitals );
        }

        auto wallet = CharacterWalletRepository().findByCharacterId( character->idCharacter() );
        if ( wallet ) {
            character->setWallet( *wallet );
        }

        return character;
    }

    return nullptr;
}

bool CharacterRepository::updateCurrentHub( int idCharacter, const std::string& idHub ) {
    const std::string sql = R"SQL(
        UPDATE character SET
            id_hub = ?
        WHERE id_character = ?
    )SQL";

    Database::Query query( _db, sql );
    query.bindText( 1, idHub );
    query.bindInt( 2, idCharacter );

    return query.exec();
}

bool CharacterRepository::updateAppearance( int idCharacter, const Domain::CharacterAppearance& appearance ) {
    const std::string sql = R"SQL(
        UPDATE character SET
            id_body = ?,
            id_skin_tone = ?,
            id_hair = ?,
            id_hair_color = ?
        WHERE id_character = ?
    )SQL";

    Database::Query query( _db, sql );
    query.bindText( 1, appearance.body() );
    query.bindText( 2, appearance.skinTone() );
    query.bindText( 3, appearance.hair() );
    query.bindText( 4, appearance.hairColor() );
    query.bindInt( 5, idCharacter );

    return query.exec();
}

} // namespace Repository
