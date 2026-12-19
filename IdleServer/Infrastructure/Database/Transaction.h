#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <mutex>

#include <sqlite3.h>

namespace Database {

class Transaction {
public:
    explicit Transaction( sqlite3* db );
    ~Transaction();

    Transaction( const Transaction& ) = delete;
    Transaction& operator=( const Transaction& ) = delete;

    bool valid() const;
    bool commit();

private:
    std::unique_lock<std::recursive_mutex> _lock;
    sqlite3* _db;
    bool _owner;
    bool _valid;
    bool _finished;

    static std::recursive_mutex& writeMutex();
};

} // namespace Database

#endif // TRANSACTION_H
