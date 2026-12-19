#include "HubTreasuryRepository.h"

#include <algorithm>
#include <limits>

#include <Infrastructure/Database/Query.h>

namespace {

int clampToInt( long long value ) {
    return static_cast<int>( ( std::min )( value, static_cast<long long>( ( std::numeric_limits<int>::max )() ) ) );
}

} // namespace

namespace Repository {

HubTreasuryRepository::HubTreasuryRepository() :
    Repository() {
}

bool HubTreasuryRepository::updateTreasury( const std::string& idHub, const Domain::HubTreasury& treasury ) {
    const std::string sql = R"SQL(
        INSERT INTO hub_treasury (
            id_hub,
            id_currency,
            amount,
            total_received,
            total_paid
        ) VALUES (?, ?, ?, ?, ?)
        ON CONFLICT (id_hub, id_currency) DO UPDATE SET
            amount = excluded.amount,
            total_received = excluded.total_received,
            total_paid = excluded.total_paid
    )SQL";

    bool success = true;

    for ( const auto& [ idCurrency, amount ] : treasury.balances() ) {
        auto received = treasury.received().find( idCurrency );
        auto paid = treasury.paid().find( idCurrency );

        Database::Query query( _db, sql );
        query.bindText( 1, idHub );
        query.bindText( 2, idCurrency );
        query.bindInt( 3, amount );
        query.bindInt( 4, received != treasury.received().end() ? clampToInt( received->second ) : 0 );
        query.bindInt( 5, paid != treasury.paid().end() ? clampToInt( paid->second ) : 0 );
        success &= query.exec();
    }

    return success;
}

std::map<std::string, Domain::HubTreasury> HubTreasuryRepository::findAll() {
    const std::string sql = R"SQL(
        SELECT id_hub, id_currency, amount, total_received, total_paid
        FROM hub_treasury
    )SQL";
    Database::Query query( _db, sql );

    std::map<std::string, Domain::HubTreasury> treasuries;

    while ( query.step() ) {
        treasuries[ query.getColumnText( 0 ) ].restore( query.getColumnText( 1 ), query.getColumnInt( 2 ), query.getColumnInt( 3 ), query.getColumnInt( 4 ) );
    }

    return treasuries;
}

} // namespace Repository
