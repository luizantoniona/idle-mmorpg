#ifndef HUBCOST_H
#define HUBCOST_H

#include <string>

namespace Domain {

class HubCost {
public:
    HubCost();

    std::string id() const;
    void setId( const std::string& id );

    int amount() const;
    void setAmount( int amount );

private:
    std::string _id;
    int _amount;
};

} // namespace Domain

#endif // HUBCOST_H
