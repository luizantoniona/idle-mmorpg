#include "CharacterRepository.h"

#include <exception>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include <Domain/Appearance/AppearanceCatalog.h>

#include <Infrastructure/Database/Query.h>
#include <Infrastructure/Database/Transaction.h>

#include "CharacterBeltRepository.h"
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
const std::vector<std::pair<std::string, std::string>> APPEARANCE_COLUMNS = {
    { Domain::AppearanceCatalog::FIELD_BODY, "id_body" },
    { Domain::AppearanceCatalog::FIELD_SKIN_TONE, "id_skin_tone" },
    { Domain::AppearanceCatalog::FIELD_FACE, "id_face" },
    { Domain::AppearanceCatalog::FIELD_EARS, "id_ears" },
    { Domain::AppearanceCatalog::FIELD_NOSE, "id_nose" },
    { Domain::AppearanceCatalog::FIELD_EYES, "id_eyes" },
    { Domain::AppearanceCatalog::FIELD_EYE_COLOR, "id_eye_color" },
    { Domain::AppearanceCatalog::FIELD_MOUTH, "id_mouth" },
    { Domain::AppearanceCatalog::FIELD_HAIR, "id_hair" },
    { Domain::AppearanceCatalog::FIELD_HAIR_COLOR, "id_hair_color" },
    { Domain::AppearanceCatalog::FIELD_BEARD, "id_beard" },
};

std::string appearanceColumns() {
    std::string columns;

    for ( const auto& [ field, column ] : APPEARANCE_COLUMNS ) {
        columns += ( columns.empty() ? "" : ", " ) + column;
    }

    return columns;
}

std::string appearancePlaceholders() {
    std::string placeholders;

    for ( size_t index = 0; index < APPEARANCE_COLUMNS.size(); ++index ) {
        placeholders += index == 0 ? "?" : ", ?";
    }

    return placeholders;
}

std::string appearanceAssignments() {
    std::string assignments;

    for ( const auto& [ field, column ] : APPEARANCE_COLUMNS ) {
        assignments += ( assignments.empty() ? "" : ", " ) + column + " = ?";
    }

    return assignments;
}

Domain::CharacterAppearance appearanceFromRow( Database::Query& query, int firstColumn ) {
    Domain::CharacterAppearance appearance;

    for ( size_t index = 0; index < APPEARANCE_COLUMNS.size(); ++index ) {
        appearance.setValue( APPEARANCE_COLUMNS[ index ].first, query.getColumnText( firstColumn + static_cast<int>( index ) ) );
    }

    return appearance;
}

void bindAppearance( Database::Query& query, int firstParameter, const Domain::CharacterAppearance& appearance ) {
    for ( size_t index = 0; index < APPEARANCE_COLUMNS.size(); ++index ) {
        query.bindText( firstParameter + static_cast<int>( index ), appearance.value( APPEARANCE_COLUMNS[ index ].first ) );
    }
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

    const std::string sql = "INSERT INTO character ( id_user, ds_name, id_hub, " + appearanceColumns() + " ) VALUES ( ?, ?, ?, " + appearancePlaceholders() + " )";
    Database::Query query( _db, sql );

    query.bindInt( 1, idUser );
    query.bindText( 2, dsName );
    query.bindText( 3, idHub );
    bindAppearance( query, 4, appearance );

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
        success &= CharacterBeltRepository().updateBelt( idCharacter, character.belt() );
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
    const std::string sql = "SELECT id_character, id_user, ds_name, id_hub, " + appearanceColumns() + " FROM character WHERE id_user = ?";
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

        auto equipment = CharacterEquipmentRepository().findByCharacterId( character->idCharacter() );
        if ( equipment ) {
            character->setEquipment( *equipment );
        }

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
    const std::string sql = "SELECT id_character, id_user, ds_name, id_hub, " + appearanceColumns() + " FROM character WHERE id_user = ? AND id_character = ?";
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

        auto belt = CharacterBeltRepository().findByCharacterId( character->idCharacter() );
        if ( belt ) {
            character->setBelt( *belt );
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
    const std::string sql = "UPDATE character SET " + appearanceAssignments() + " WHERE id_character = ?";

    Database::Query query( _db, sql );
    bindAppearance( query, 1, appearance );
    query.bindInt( static_cast<int>( APPEARANCE_COLUMNS.size() ) + 1, idCharacter );

    return query.exec();
}

} // namespace Repository
