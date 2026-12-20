#ifndef HUB_H
#define HUB_H

#include <memory>
#include <string>
#include <vector>

#include <Domain/Action/Action.h>
#include <Domain/Stage/Stage.h>

#include "HubCost.h"
#include "HubHotspot.h"
#include "HubRequirement.h"
#include "HubSceneLayer.h"

namespace Domain {

class Hub {
public:
    Hub();

    std::string id() const;
    void setId( const std::string& id );

    std::string name() const;
    void setName( const std::string& name );

    std::string description() const;
    void setDescription( const std::string& description );

    std::vector<std::unique_ptr<Stage>>& stages();
    const std::vector<std::unique_ptr<Stage>>& stages() const;

    void addStage( std::unique_ptr<Stage> stage );

    Stage* stageByLevel( int stageLevel );
    bool hasStageByLevel( int stageLevel ) const;
    int lastStageLevel() const;

    bool hasUnlock() const;
    void setHasUnlock( bool hasUnlock );

    int unlockMinLevel() const;
    void setUnlockMinLevel( int unlockMinLevel );

    const std::vector<HubCost>& unlockCosts() const;
    void addUnlockCost( const HubCost& cost );

    const std::vector<HubRequirement>& unlockRequirements() const;
    void addUnlockRequirement( const HubRequirement& requirement );

    int mapX() const;
    int mapY() const;
    void setMapPosition( int x, int y );

    const std::vector<Action>& actions() const;
    void setActions( const std::vector<Action>& actions );

    const std::vector<std::unique_ptr<HubHotspot>>& hotspots() const;
    void setHotspots( std::vector<std::unique_ptr<HubHotspot>> hotspots );

    const std::vector<HubSceneLayer>& sceneLayers() const;
    void setSceneLayers( const std::vector<HubSceneLayer>& sceneLayers );

    bool hasHero() const;
    int heroX() const;
    int heroY() const;
    void setHero( int x, int y );

private:
    std::vector<std::unique_ptr<Stage>> _stages;
    std::vector<Action> _actions;
    std::vector<std::unique_ptr<HubHotspot>> _hotspots;
    std::vector<HubSceneLayer> _sceneLayers;
    std::vector<HubCost> _unlockCosts;
    std::vector<HubRequirement> _unlockRequirements;
    std::string _id;
    std::string _name;
    std::string _description;
    int _unlockMinLevel;
    int _heroX;
    int _heroY;
    int _mapX;
    int _mapY;
    bool _hasUnlock;
    bool _hasHero;
};

} // namespace Domain

#endif // HUB_H
