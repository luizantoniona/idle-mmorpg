#ifndef WORLD_H
#define WORLD_H

#include <memory>
#include <string>
#include <vector>

#include "Hub.h"

namespace Domain {

class World {
public:
    World();

    std::vector<std::unique_ptr<Hub>>& hubs();
    const std::vector<std::unique_ptr<Hub>>& hubs() const;

    void addHub( std::unique_ptr<Hub> hub );

    Hub* hubById( const std::string& idHub );
    Hub* startingHub();

private:
    std::vector<std::unique_ptr<Hub>> _hubs;
};

} // namespace Domain

#endif // WORLD_H
