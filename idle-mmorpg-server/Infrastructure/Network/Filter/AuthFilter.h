#ifndef AUTHFILTER_H
#define AUTHFILTER_H

#include <drogon/HttpFilter.h>

#include <Infrastructure/Network/NetworkSession.h>

namespace Network {

class AuthFilter : public drogon::HttpFilter<AuthFilter> {
public:
    void doFilter( const drogon::HttpRequestPtr& request, drogon::FilterCallback&& callback, drogon::FilterChainCallback&& chainCallback ) override;

    static const NetworkSession& session( const drogon::HttpRequestPtr& request );
};

} // namespace Network

#endif // AUTHFILTER_H
