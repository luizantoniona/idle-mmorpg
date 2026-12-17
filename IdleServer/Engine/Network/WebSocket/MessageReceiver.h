#ifndef MESSAGERECEIVER_H
#define MESSAGERECEIVER_H

#include <string>

#include <Engine/Manager/World/WorldManager.h>

namespace Network {

class MessageReceiver {
public:
    MessageReceiver();

    void receive( const std::string& sessionId, const std::string& message );

private:
    Manager::WorldManager* _worldManager;
};

} // namespace Network

#endif // MESSAGERECEIVER_H
