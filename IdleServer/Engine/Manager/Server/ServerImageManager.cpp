#include "ServerImageManager.h"

#include <algorithm>
#include <fstream>
#include <iostream>

namespace Manager {

bool ServerImageManager::loadImage( const std::string& id, const std::string& filePath ) {
    if ( hasImage( id ) ) {
        return true;
    }

    std::ifstream file( filePath, std::ios::binary );
    if ( !file.is_open() ) {
        std::cerr << "ServerImageManager: failed to load image: " << filePath << std::endl;
        return false;
    }

    std::vector<unsigned char> buffer( ( std::istreambuf_iterator<char>( file ) ), std::istreambuf_iterator<char>() );

    _images[ id ] = std::move( buffer );
    _contentTypes[ id ] = contentTypeFor( filePath );

    return true;
}

bool ServerImageManager::hasImage( const std::string& id ) const {
    return _images.find( id ) != _images.end();
}

const std::vector<unsigned char>* ServerImageManager::imageById( const std::string& id ) const {
    auto it = _images.find( id );
    if ( it == _images.end() ) {
        return nullptr;
    }

    return &it->second;
}

std::string ServerImageManager::contentTypeById( const std::string& id ) const {
    auto it = _contentTypes.find( id );
    if ( it == _contentTypes.end() ) {
        return "application/octet-stream";
    }

    return it->second;
}

std::string ServerImageManager::contentTypeFor( const std::string& filePath ) {
    const size_t dot = filePath.rfind( '.' );
    if ( dot == std::string::npos ) {
        return "application/octet-stream";
    }

    std::string extension = filePath.substr( dot + 1 );
    std::transform( extension.begin(), extension.end(), extension.begin(), ::tolower );

    if ( extension == "png" ) {
        return "image/png";
    }

    if ( extension == "jpg" || extension == "jpeg" ) {
        return "image/jpeg";
    }

    if ( extension == "gif" ) {
        return "image/gif";
    }

    if ( extension == "svg" ) {
        return "image/svg+xml";
    }

    return "application/octet-stream";
}

} // namespace Manager
