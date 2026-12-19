#ifndef WORLDINSTANCE_H
#define WORLDINSTANCE_H

#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include <Domain/World/World.h>
#include <Engine/Instance/Character/CharacterInstance.h>
#include <Engine/Instance/Stage/StageInstance.h>
#include <Engine/Instance/World/Command/WorldCommand.h>
#include <Engine/Instance/World/Controller/HubEconomyController.h>
#include <Engine/Message/MessageReceiverType.h>

namespace Engine {

class WorldInstance {
public:
    explicit WorldInstance( Domain::World* world );

    void enqueueCommand( std::unique_ptr<WorldCommand> command );

    bool addCharacter( const std::string& sessionId, std::unique_ptr<CharacterInstance> characterInstance );
    void removeCharacter( const std::string& sessionId, const int idCharacter );
    bool moveCharacter( const std::string& sessionId, CharacterInstance* characterInstance, StageInstance* currentStageInstance, Domain::Stage* nextStage );

    StageInstance* characterStageInstance( const std::string& sessionId );

    void tick();

    void saveAll();

    void handleMessage( const std::string& sessionId, const MessageReceiverType type, const Json::Value& payload );

private:
    void unlockHub( CharacterInstance* characterInstance, const std::string& idHub );
    void travelToHub( const std::string& sessionId, CharacterInstance* characterInstance, StageInstance* currentStageInstance, const std::string& idHub );
    void sendHubMessages( CharacterInstance* characterInstance );
    void editAppearance( CharacterInstance* characterInstance, const Json::Value& payload );
    void sendAppearance( CharacterInstance* characterInstance );
    void sendWorldMap( CharacterInstance* characterInstance );
    Json::Value featuresJson( const Domain::Hub& hub ) const;
    Json::Value unlockJson( Domain::Character& character, const Domain::Hub& hub ) const;
    bool isHubUnlocked( Domain::Character& character, const Domain::Hub& hub ) const;
    bool isHubDiscovered( Domain::Character& character, const Domain::Hub& hub ) const;
    bool isRequirementMet( Domain::Character& character, const Domain::HubRequirement& requirement ) const;
    bool isHubCompleted( Domain::Character& character, const Domain::Hub& hub ) const;
    bool areRequirementsMet( Domain::Character& character, const Domain::Hub& hub ) const;

    void processCommands();

    bool hasCharacterLocked( const std::string& sessionId, const int idCharacter ) const;

private:
    mutable std::mutex _mutex;
    mutable std::mutex _commandMutex;
    Domain::World* _world;
    std::vector<std::unique_ptr<WorldCommand>> _commands;
    std::unique_ptr<HubEconomyController> _economyController;
    std::unordered_map<std::string, std::unique_ptr<CharacterInstance>> _characters;
    std::map<std::pair<std::string, int>, std::unique_ptr<StageInstance>> _stages;
    std::unordered_map<std::string, StageInstance*> _characterToStage;
};

} // namespace Engine

#endif // WORLDINSTANCE_H
