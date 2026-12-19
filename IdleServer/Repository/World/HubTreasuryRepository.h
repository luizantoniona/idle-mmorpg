#ifndef HUBTREASURYREPOSITORY_H
#define HUBTREASURYREPOSITORY_H

#include <map>
#include <string>

#include <Domain/World/HubTreasury.h>
#include <Repository/Repository.h>

namespace Repository {

class HubTreasuryRepository : public Repository {
public:
    explicit HubTreasuryRepository();

    bool updateTreasury( const std::string& idHub, const Domain::HubTreasury& treasury );

    std::map<std::string, Domain::HubTreasury> findAll();
};

} // namespace Repository

#endif // HUBTREASURYREPOSITORY_H
