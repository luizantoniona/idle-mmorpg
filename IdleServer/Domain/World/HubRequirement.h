#ifndef HUBREQUIREMENT_H
#define HUBREQUIREMENT_H

#include <string>

namespace Domain {

class HubRequirement {
public:
    HubRequirement();

    std::string idHub() const;
    void setIdHub( const std::string& idHub );

    int stage() const;
    void setStage( int stage );

private:
    std::string _idHub;
    int _stage;
};

} // namespace Domain

#endif // HUBREQUIREMENT_H
