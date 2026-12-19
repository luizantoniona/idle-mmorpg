#include "Transaction.h"

#include <iostream>

namespace Database {

Transaction::Transaction( sqlite3* db ) :
    _lock( writeMutex() ),
    _db( db ),
    _owner( false ),
    _valid( db != nullptr ),
    _finished( false ) {

    if ( !_valid || sqlite3_get_autocommit( _db ) == 0 ) {
        return;
    }

    if ( sqlite3_exec( _db, "BEGIN IMMEDIATE;", nullptr, nullptr, nullptr ) != SQLITE_OK ) {
        std::cerr << "Transaction::Transaction [BEGIN FAILED] " << sqlite3_errmsg( _db ) << std::endl;
        _valid = false;
        return;
    }

    _owner = true;
}

Transaction::~Transaction() {
    if ( _owner && !_finished ) {
        sqlite3_exec( _db, "ROLLBACK;", nullptr, nullptr, nullptr );
    }
}

bool Transaction::valid() const {
    return _valid;
}

bool Transaction::commit() {
    if ( !_valid ) {
        return false;
    }

    if ( !_owner ) {
        return true;
    }

    _finished = true;

    if ( sqlite3_exec( _db, "COMMIT;", nullptr, nullptr, nullptr ) != SQLITE_OK ) {
        std::cerr << "Transaction::commit [COMMIT FAILED] " << sqlite3_errmsg( _db ) << std::endl;
        sqlite3_exec( _db, "ROLLBACK;", nullptr, nullptr, nullptr );
        return false;
    }

    return true;
}

std::recursive_mutex& Transaction::writeMutex() {
    static std::recursive_mutex mutex;
    return mutex;
}

} // namespace Database
