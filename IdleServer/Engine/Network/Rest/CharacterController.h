#ifndef NETWORKCHARACTERCONTROLLER_H
#define NETWORKCHARACTERCONTROLLER_H

#include <drogon/HttpController.h>

#include <Infrastructure/Network/Filter/AuthFilter.h>

namespace Network {

class CharacterController : public drogon::HttpController<CharacterController> {
public:
    METHOD_LIST_BEGIN
    ADD_METHOD_TO( CharacterController::create, "/create", drogon::Post, drogon::Options, "Network::AuthFilter" );
    ADD_METHOD_TO( CharacterController::remove, "/remove", drogon::Post, drogon::Options, "Network::AuthFilter" );
    ADD_METHOD_TO( CharacterController::list, "/characters", drogon::Get, drogon::Options, "Network::AuthFilter" );
    ADD_METHOD_TO( CharacterController::appearance, "/appearance", drogon::Get, drogon::Options, "Network::AuthFilter" );
    ADD_METHOD_TO( CharacterController::currencies, "/currencies", drogon::Get, drogon::Options, "Network::AuthFilter" );
    METHOD_LIST_END

    void create( const drogon::HttpRequestPtr& request, std::function<void( const drogon::HttpResponsePtr& )>&& callback ) const;

    void remove( const drogon::HttpRequestPtr& request, std::function<void( const drogon::HttpResponsePtr& )>&& callback ) const;

    void list( const drogon::HttpRequestPtr& request, std::function<void( const drogon::HttpResponsePtr& )>&& callback ) const;

    void appearance( const drogon::HttpRequestPtr& request, std::function<void( const drogon::HttpResponsePtr& )>&& callback ) const;

    void currencies( const drogon::HttpRequestPtr& request, std::function<void( const drogon::HttpResponsePtr& )>&& callback ) const;
};

} // namespace Network

#endif // NETWORKCHARACTERCONTROLLER_H
