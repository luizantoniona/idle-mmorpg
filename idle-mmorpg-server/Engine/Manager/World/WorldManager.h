#ifndef WORLDMANAGER_H
#define WORLDMANAGER_H

#include <atomic>
#include <functional>
#include <memory>
#include <thread>

#include <Domain/Character/Character.h>
#include <Domain/World/World.h>
#include <Engine/Instance/World/WorldInstance.h>

namespace Manager {

class WorldManager {
public:
    WorldManager();
    ~WorldManager();

    Engine::WorldInstance* worldInstance();

    void initialize( const std::string& mapPath );
    void finalize();

    std::string startingHubId() const;

    void addCharacter( const std::string& sessionId, std::unique_ptr<Domain::Character> character, std::function<void( bool )> onResult );
    void removeCharacter( const std::string& sessionId, const int idCharacter );

    void handleMessage( const std::string& sessionId, const Engine::MessageReceiverType type, const Json::Value& payload );

private:
    std::atomic<bool> _running;
    std::thread _thread;
    std::unique_ptr<Domain::World> _world;
    std::unique_ptr<Engine::WorldInstance> _worldInstance;
};

} // namespace Manager

#endif // WORLDMANAGER_H
