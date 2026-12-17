#ifndef HUBFACTORY_H
#define HUBFACTORY_H

#include <memory>
#include <string>

#include <Domain/World/Hub.h>

namespace Manager {

class HubFactory {
public:
    static std::unique_ptr<Domain::Hub> createHub( const std::string& worldPath, const std::string& idHub );
};

} // namespace Manager

#endif // HUBFACTORY_H
