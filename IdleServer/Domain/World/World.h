#ifndef WORLD_H
#define WORLD_H

#include <memory>
#include <string>
#include <utility>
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
    void setStartingHub( const std::string& idHub );

    void addRoute( const std::string& idHubA, const std::string& idHubB );
    bool connected( const std::string& idHubA, const std::string& idHubB ) const;
    std::vector<std::string> neighbors( const std::string& idHub ) const;

    int mapWidth() const;
    int mapHeight() const;
    void setMapSize( int width, int height );

private:
    std::vector<std::unique_ptr<Hub>> _hubs;
    std::vector<std::pair<std::string, std::string>> _routes;
    std::string _startingHub;
    int _mapWidth;
    int _mapHeight;
};

} // namespace Domain

#endif // WORLD_H
