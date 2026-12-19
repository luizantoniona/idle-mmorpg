#ifndef CREATUREARTLAYER_H
#define CREATUREARTLAYER_H

#include <string>

namespace Domain {

class CreatureArtLayer {
public:
    CreatureArtLayer();
    CreatureArtLayer( const std::string& id, const std::string& image );

    std::string id() const;
    std::string image() const;

private:
    std::string _id;
    std::string _image;
};

} // namespace Domain

#endif // CREATUREARTLAYER_H
