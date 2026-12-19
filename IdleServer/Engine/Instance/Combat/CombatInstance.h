#ifndef COMBATINSTANCE_H
#define COMBATINSTANCE_H

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include <Domain/Stage/Stage.h>
#include <Engine/Instance/Character/CharacterInstance.h>
#include <Engine/Message/MessageReceiverType.h>

#include "CombatState.h"
#include "Controller/CombatController.h"

namespace Engine {

class CombatInstance {
public:
    explicit CombatInstance( Domain::Stage* stage, const std::string& id, const std::string& name );
    ~CombatInstance();

    std::string id() const;

    const std::unordered_map<std::string, CharacterInstance*>& characters() const;

    bool canJoin() const;
    bool isFinished() const;

    Json::Value instanceToJson() const;
    Json::Value combatToJson() const;

    void addCharacter( const std::string& sessionId, CharacterInstance* characterInstance );
    void removeCharacter( const std::string& sessionId );

    void shutdown();

    void tick();

    void handleMessage( const std::string& sessionId, MessageReceiverType type, const Json::Value& payload );

private:
    std::string _id;
    std::string _name;
    std::string _result;
    Domain::Stage* _stage;
    std::unordered_map<std::string, CharacterInstance*> _characters;
    std::unordered_map<std::string, bool> _ready;
    std::vector<std::unique_ptr<Domain::Creature>> _creatures;

    std::unique_ptr<CombatController> _combatController;

    CombatState _state;
    int _restCounter;
    bool _closed;

    void tickWaiting();
    void tickRunning();
    void tickFinished();

    bool canStartRound() const;
    bool shouldRepeat() const;

    void startRound();
    void finishRound( const std::string& result );
    void resetRound();

    void notifyCombat();

    void spawnCreatures();

    void castSpell( const std::string& sessionId, const std::string& idSpell );

    void processCharatersTurn();
    void processCreaturesTurn();

    bool allCreaturesDead() const;

    Domain::Creature* firstAliveCreature();
    CharacterInstance* firstAliveCharacter();
};

} // namespace Engine

#endif // COMBATINSTANCE_H
