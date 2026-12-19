#ifndef CHARACTERSTAGE_H
#define CHARACTERSTAGE_H

#include <json/json.h>

#include "CharacterStageObjective.h"

namespace Domain {

class CharacterStage {
public:
    CharacterStage();

    Json::Value toJson() const;

    std::string idHub() const;
    void setIdHub( const std::string& idHub );

    int stageLevel() const;
    void setStageLevel( int stageLevel );

    bool completed() const;
    void setCompleted( bool completed );

    bool unlocked() const;
    void setUnlocked( bool unlocked );

    std::vector<CharacterStageObjective>& objectives();
    const std::vector<CharacterStageObjective>& objectives() const;
    void setObjectives( const std::vector<CharacterStageObjective>& objectives );
    void addObjective( const CharacterStageObjective& objective );

private:
    std::vector<CharacterStageObjective> _objectives;
    std::string _idHub;
    int _stageLevel;
    bool _completed;
    bool _unlocked;
};

} // namespace Domain

#endif // CHARACTERSTAGE_H
