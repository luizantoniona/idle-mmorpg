#include "CharacterHubRepository.h"

#include <Infrastructure/Database/Query.h>

namespace Repository {

CharacterHubRepository::CharacterHubRepository() :
    Repository() {
}

bool CharacterHubRepository::createHub( int idCharacter, const std::string& idHub, bool unlocked ) {
    const std::string sql = R"SQL(
        INSERT INTO character_hub (
            id_character,
            id_hub,
            stage_level,
            completed,
            unlocked
        ) VALUES (?, ?, 1, 0, ?)
    )SQL";

    Database::Query query( _db, sql );
    query.bindInt( 1, idCharacter );
    query.bindText( 2, idHub );
    query.bindInt( 3, unlocked ? 1 : 0 );

    return query.exec();
}

bool CharacterHubRepository::updateHubs( int idCharacter, const std::map<std::string, Domain::CharacterStage>& hubs ) {
    bool success = true;

    for ( const auto& [ idHub, stage ] : hubs ) {
        if ( idHub.empty() ) {
            continue;
        }

        success &= saveHub( idCharacter, idHub, stage );
        success &= saveObjectives( idCharacter, idHub, stage );
    }

    return success;
}

std::map<std::string, Domain::CharacterStage> CharacterHubRepository::findAllByCharacterId( int idCharacter ) {
    std::map<std::string, Domain::CharacterStage> hubs;

    const std::string hubSql = R"SQL(
        SELECT
            id_hub,
            stage_level,
            completed,
            unlocked
        FROM character_hub
        WHERE id_character = ?
    )SQL";

    Database::Query hubQuery( _db, hubSql );
    hubQuery.bindInt( 1, idCharacter );

    while ( hubQuery.step() ) {
        Domain::CharacterStage stage;
        stage.setIdHub( hubQuery.getColumnText( 0 ) );
        stage.setStageLevel( hubQuery.getColumnInt( 1 ) );
        stage.setCompleted( hubQuery.getColumnInt( 2 ) != 0 );
        stage.setUnlocked( hubQuery.getColumnInt( 3 ) != 0 );

        hubs[ stage.idHub() ] = stage;
    }

    const std::string objectiveSql = R"SQL(
        SELECT
            id_hub,
            current_amount
        FROM character_objective
        WHERE id_character = ?
        ORDER BY id_hub, position
    )SQL";

    Database::Query objectiveQuery( _db, objectiveSql );
    objectiveQuery.bindInt( 1, idCharacter );

    while ( objectiveQuery.step() ) {
        auto hubIterator = hubs.find( objectiveQuery.getColumnText( 0 ) );

        if ( hubIterator == hubs.end() ) {
            continue;
        }

        Domain::CharacterStageObjective objective;
        objective.setCurrentAmount( objectiveQuery.getColumnInt( 1 ) );

        hubIterator->second.addObjective( objective );
    }

    return hubs;
}

bool CharacterHubRepository::saveHub( int idCharacter, const std::string& idHub, const Domain::CharacterStage& stage ) {
    const std::string sql = R"SQL(
        INSERT INTO character_hub (
            id_character,
            id_hub,
            stage_level,
            completed,
            unlocked
        ) VALUES (?, ?, ?, ?, ?)
        ON CONFLICT(id_character, id_hub) DO UPDATE SET
            stage_level = excluded.stage_level,
            completed = excluded.completed,
            unlocked = excluded.unlocked
    )SQL";

    Database::Query query( _db, sql );
    query.bindInt( 1, idCharacter );
    query.bindText( 2, idHub );
    query.bindInt( 3, stage.stageLevel() );
    query.bindInt( 4, stage.completed() ? 1 : 0 );
    query.bindInt( 5, stage.unlocked() ? 1 : 0 );

    return query.exec();
}

bool CharacterHubRepository::saveObjectives( int idCharacter, const std::string& idHub, const Domain::CharacterStage& stage ) {
    const std::string deleteSql = R"SQL(
        DELETE FROM character_objective
        WHERE id_character = ? AND id_hub = ?
    )SQL";

    Database::Query deleteQuery( _db, deleteSql );
    deleteQuery.bindInt( 1, idCharacter );
    deleteQuery.bindText( 2, idHub );

    if ( !deleteQuery.exec() ) {
        return false;
    }

    const std::string insertSql = R"SQL(
        INSERT INTO character_objective (
            id_character,
            id_hub,
            position,
            current_amount
        ) VALUES (?, ?, ?, ?)
    )SQL";

    bool success = true;
    int position = 0;

    for ( const auto& objective : stage.objectives() ) {
        Database::Query insertQuery( _db, insertSql );
        insertQuery.bindInt( 1, idCharacter );
        insertQuery.bindText( 2, idHub );
        insertQuery.bindInt( 3, position );
        insertQuery.bindInt( 4, objective.currentAmount() );

        success &= insertQuery.exec();

        ++position;
    }

    return success;
}

} // namespace Repository
