#ifndef CHARACTERBELT_H
#define CHARACTERBELT_H

#include <string>
#include <vector>

namespace Domain {

class CharacterBelt {
public:
    CharacterBelt();

    int size() const;
    void resize( int size );

    const std::string& item( int slot ) const;
    void setItem( int slot, const std::string& idItem );
    void clearItem( const std::string& idItem );

    int cooldown( int slot ) const;
    void setCooldown( int slot, int ticks );

    bool isValidSlot( int slot ) const;

private:
    std::vector<std::string> _items;
    std::vector<int> _cooldowns;
};

} // namespace Domain

#endif // CHARACTERBELT_H
