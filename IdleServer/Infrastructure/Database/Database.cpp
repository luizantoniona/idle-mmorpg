#include "Database.h"

#include <fstream>
#include <iostream>
#include <sstream>

namespace Database {

Database::Database() :
    _database( nullptr ),
    _databasePath( "" ),
    _schemaPath( "" ) {
}

Database::~Database() {
    close();
}

bool Database::create() {
    if ( !open() ) {
        return false;
    }

    std::ifstream schemaFile( _schemaPath );

    if ( !schemaFile ) {
        std::cerr << "[Database][create] schema file not found: '" << _schemaPath << "'" << std::endl;
        return false;
    }

    std::stringstream schema;
    schema << schemaFile.rdbuf();

    char* errorMsg = nullptr;

    if ( sqlite3_exec( _database, schema.str().c_str(), nullptr, nullptr, &errorMsg ) != SQLITE_OK ) {
        std::cerr << "[Database][create] " << errorMsg << std::endl;
        sqlite3_free( errorMsg );
        return false;
    }

    return true;
}

bool Database::migrate() {
    if ( !open() ) {
        return false;
    }

    char* errorMsg = nullptr;

    const char* MIGRATION_TABLE_SQL = R"SQL(
        CREATE TABLE IF NOT EXISTS schema_migrations (
            id INTEGER PRIMARY KEY,
            name TEXT NOT NULL,
            executed DATETIME DEFAULT CURRENT_TIMESTAMP
        );
    )SQL";

    if ( sqlite3_exec( _database, MIGRATION_TABLE_SQL, nullptr, nullptr, &errorMsg ) != SQLITE_OK ) {
        std::cerr << "[Database][migrate] " << errorMsg << std::endl;
        sqlite3_free( errorMsg );
        return false;
    }

    // TODO: Run the SQL migrations in the future if they have not been run yet

    return true;
}

bool Database::initialize( const std::string& databasePath, const std::string& schemaPath ) {
    _databasePath = databasePath;
    _schemaPath = schemaPath;
    return open() && create() && migrate();
}

sqlite3* Database::database() {
    return _database;
}

bool Database::open() {
    if ( _database != nullptr ) {
        return true;
    }

    int returnCode = sqlite3_open( _databasePath.c_str(), &_database );
    if ( returnCode ) {
        std::cerr << "[Database][open]" << sqlite3_errmsg( _database ) << std::endl;
        _database = nullptr;
        return false;
    }

    sqlite3_exec( _database, "PRAGMA foreign_keys = ON;", nullptr, nullptr, nullptr );
    sqlite3_exec( _database, "PRAGMA journal_mode = WAL;", nullptr, nullptr, nullptr );
    sqlite3_exec( _database, "PRAGMA synchronous = NORMAL;", nullptr, nullptr, nullptr );
    sqlite3_busy_timeout( _database, 5000 );

    return true;
}

void Database::close() {
    if ( _database != nullptr ) {
        sqlite3_close( _database );
        _database = nullptr;
    }
}

} // namespace Database
