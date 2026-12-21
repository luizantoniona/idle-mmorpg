#ifndef CHARACTERACTIONOPTION_H
#define CHARACTERACTIONOPTION_H

#include <string>

namespace Domain {

class CharacterActionOption {
public:
    CharacterActionOption();

    const std::string& id() const;
    void setId( const std::string& id );

    int minSkillLevel() const;
    void setMinSkillLevel( int minSkillLevel );

    double duration() const;
    void setDuration( double duration );

    int experience() const;
    void setExperience( int experience );

    const std::string& itemId() const;
    void setItemId( const std::string& id );

    const std::string& itemName() const;
    void setItemName( const std::string& name );

    const std::string& itemIcon() const;
    void setItemIcon( const std::string& icon );

    std::string description() const;
    void setDescription( const std::string& description );

private:
    std::string _id;
    std::string _itemId;
    std::string _itemName;
    std::string _itemIcon;
    std::string _description;
    double _duration;
    int _minSkillLevel;
    int _experience;
};

} // namespace Domain

#endif // CHARACTERACTIONOPTION_H
