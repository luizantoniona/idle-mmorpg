#include "ImageController.h"

#include <Engine/Manager/Server/ServerImageManager.h>
#include <Shared/Commons/Singleton.h>

namespace Network {

void ImageController::image( const drogon::HttpRequestPtr& request, std::function<void( const drogon::HttpResponsePtr& )>&& callback, std::string name ) const {
    auto& imageManager = Commons::Singleton<Manager::ServerImageManager>::instance();

    const auto* imageBuffer = imageManager.imageById( name );
    if ( !imageBuffer ) {
        auto resp = drogon::HttpResponse::newHttpResponse();
        resp->setStatusCode( drogon::k404NotFound );
        resp->setBody( "Image not found: " + name );
        callback( resp );
        return;
    }

    auto resp = drogon::HttpResponse::newHttpResponse();
    resp->setStatusCode( drogon::k200OK );
    resp->setContentTypeString( imageManager.contentTypeById( name ) );

    resp->setBody( std::string( imageBuffer->begin(), imageBuffer->end() ) );

    callback( resp );
}

} // namespace Network
