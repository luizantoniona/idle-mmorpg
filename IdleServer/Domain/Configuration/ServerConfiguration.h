#ifndef SERVERCONFIGURATION_H
#define SERVERCONFIGURATION_H

#include <string>

namespace Domain {

class ServerConfiguration {
public:
    ServerConfiguration();

    std::string logo() const;
    void setLogo( const std::string& logo );

    std::string icon() const;
    void setIcon( const std::string& icon );

    int tickRate() const;
    void setTickRate( int tickRate );

    int threadPool() const;
    void setThreadPool( int threadPool );

private:
    std::string _logo;
    std::string _icon;
    int _tickRate;
    int _threadPool;
};

} // namespace Domain

#endif // SERVERCONFIGURATION_H
