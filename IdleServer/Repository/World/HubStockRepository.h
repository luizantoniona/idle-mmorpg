#ifndef HUBSTOCKREPOSITORY_H
#define HUBSTOCKREPOSITORY_H

#include <map>
#include <string>

#include <Domain/World/HubStock.h>
#include <Repository/Repository.h>

namespace Repository {

class HubStockRepository : public Repository {
public:
    explicit HubStockRepository();

    bool updateStock( const std::string& idHub, const Domain::HubStock& stock );

    std::map<std::string, Domain::HubStock> findAll();
};

} // namespace Repository

#endif // HUBSTOCKREPOSITORY_H
