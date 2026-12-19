#include "ServerConfiguration.h"

namespace Domain {

ServerConfiguration::ServerConfiguration() :
    _logo( "" ),
    _icon( "" ),
    _tickRate( 20 ),
    _threadPool( 4 ) {
}

std::string ServerConfiguration::logo() const {
    return _logo;
}

void ServerConfiguration::setLogo( const std::string& logo ) {
    _logo = logo;
}

std::string ServerConfiguration::icon() const {
    return _icon;
}

void ServerConfiguration::setIcon( const std::string& icon ) {
    _icon = icon;
}

int ServerConfiguration::tickRate() const {
    return _tickRate;
}

void ServerConfiguration::setTickRate( int tickRate ) {
    _tickRate = tickRate;
}

int ServerConfiguration::threadPool() const {
    return _threadPool;
}

void ServerConfiguration::setThreadPool( int threadPool ) {
    _threadPool = threadPool;
}

} // namespace Domain
