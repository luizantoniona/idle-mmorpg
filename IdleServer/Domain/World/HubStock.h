#ifndef HUBSTOCK_H
#define HUBSTOCK_H

#include <map>
#include <string>

namespace Domain {

class HubStock {
public:
    HubStock();

    const std::map<std::string, int>& items() const;

    int amount( const std::string& idItem ) const;

    void restore( const std::string& idItem, int amount );

    void add( const std::string& idItem, int amount );
    bool remove( const std::string& idItem, int amount );

    bool changed() const;
    void markSaved();

private:
    std::map<std::string, int> _items;
    bool _changed;
};

} // namespace Domain

#endif // HUBSTOCK_H
