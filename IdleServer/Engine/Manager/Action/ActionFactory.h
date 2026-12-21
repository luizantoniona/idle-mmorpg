#ifndef ACTIONFACTORY_H
#define ACTIONFACTORY_H

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include <json/json.h>

#include <Domain/Action/Action.h>

namespace Manager {

class ActionFactory {
public:
    static std::unordered_map<Domain::ActionType, std::unique_ptr<Domain::Action>> createActions( const std::string& actionsPath );

    static std::vector<Domain::Action> createHubActions( const Json::Value& actionsJson, const std::string& source );

private:
    static std::unique_ptr<Domain::Action> createAction( const std::string& actionsPath, const std::string& actionPath );
};

} // namespace Manager

#endif // ACTIONFACTORY_H
