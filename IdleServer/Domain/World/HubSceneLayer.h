#ifndef HUBSCENELAYER_H
#define HUBSCENELAYER_H

#include <string>

#include <json/json.h>

namespace Domain {

class HubSceneLayer {
public:
    HubSceneLayer();
    HubSceneLayer( const std::string& image, double parallax, bool front );

    Json::Value toJson() const;

    std::string image() const;
    double parallax() const;
    bool front() const;

private:
    std::string _image;
    double _parallax;
    bool _front;
};

} // namespace Domain

#endif // HUBSCENELAYER_H
