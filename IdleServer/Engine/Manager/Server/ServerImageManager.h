#ifndef SERVERIMAGEMANAGER_H
#define SERVERIMAGEMANAGER_H

#include <string>
#include <unordered_map>
#include <vector>

namespace Manager {

class ServerImageManager {
public:
    bool loadImage( const std::string& id, const std::string& filePath );
    bool hasImage( const std::string& id ) const;

    const std::vector<unsigned char>* imageById( const std::string& id ) const;
    std::string contentTypeById( const std::string& id ) const;

private:
    static std::string contentTypeFor( const std::string& filePath );

    std::unordered_map<std::string, std::vector<unsigned char>> _images;
    std::unordered_map<std::string, std::string> _contentTypes;
};

} // namespace Manager

#endif // SERVERIMAGEMANAGER_H
