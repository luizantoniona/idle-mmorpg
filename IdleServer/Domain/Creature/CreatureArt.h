#ifndef CREATUREART_H
#define CREATUREART_H

#include <vector>

#include <json/json.h>

#include "CreatureArtLayer.h"

namespace Domain {

class CreatureArt {
public:
    CreatureArt();

    Json::Value toJson() const;

    double x() const;
    double y() const;
    double width() const;
    double height() const;
    void setViewBox( double x, double y, double width, double height );

    std::vector<CreatureArtLayer> layers() const;
    void addLayer( const CreatureArtLayer& layer );

private:
    std::vector<CreatureArtLayer> _layers;
    double _x;
    double _y;
    double _width;
    double _height;
};

} // namespace Domain

#endif // CREATUREART_H
