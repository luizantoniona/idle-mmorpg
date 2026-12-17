#ifndef HUB_H
#define HUB_H

#include <memory>
#include <string>
#include <vector>

#include <Domain/Action/Action.h>
#include <Domain/Stage/Stage.h>

#include "HubCost.h"
#include "HubHotspot.h"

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

    bool hasUnlock() const;
    void setHasUnlock( bool hasUnlock );

    int unlockMinLevel() const;
    void setUnlockMinLevel( int unlockMinLevel );

    const std::vector<HubCost>& unlockCosts() const;
    void addUnlockCost( const HubCost& cost );

    const std::vector<Action>& actions() const;
    void setActions( const std::vector<Action>& actions );

    const std::vector<HubHotspot>& hotspots() const;
    void setHotspots( const std::vector<HubHotspot>& hotspots );

private:
    std::vector<std::unique_ptr<Stage>> _stages;
    std::vector<Action> _actions;
    std::vector<HubHotspot> _hotspots;
    std::vector<HubCost> _unlockCosts;
    std::string _id;
    std::string _name;
    std::string _description;
    int _unlockMinLevel;
    bool _hasUnlock;
};

} // namespace Domain

#endif // HUB_H
