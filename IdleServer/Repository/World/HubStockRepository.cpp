#include "HubStockRepository.h"

#include <Infrastructure/Database/Query.h>

namespace Repository {

HubStockRepository::HubStockRepository() :
    Repository() {
}

bool HubStockRepository::updateStock( const std::string& idHub, const Domain::HubStock& stock ) {
    const std::string sql = R"SQL(
        INSERT INTO hub_stock (
            id_hub,
            id_item,
            amount
        ) VALUES (?, ?, ?)
        ON CONFLICT (id_hub, id_item) DO UPDATE SET
            amount = excluded.amount
    )SQL";

    bool success = true;

    for ( const auto& [ idItem, amount ] : stock.items() ) {
        Database::Query query( _db, sql );
        query.bindText( 1, idHub );
        query.bindText( 2, idItem );
        query.bindInt( 3, amount );
        success &= query.exec();
    }

    return success;
}

std::map<std::string, Domain::HubStock> HubStockRepository::findAll() {
    const std::string sql = R"SQL(
        SELECT id_hub, id_item, amount
        FROM hub_stock
    )SQL";
    Database::Query query( _db, sql );

    std::map<std::string, Domain::HubStock> stocks;

    while ( query.step() ) {
        stocks[ query.getColumnText( 0 ) ].restore( query.getColumnText( 1 ), query.getColumnInt( 2 ) );
    }

    return stocks;
}

} // namespace Repository
