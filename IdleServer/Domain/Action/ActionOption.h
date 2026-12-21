#ifndef ACTIONOPTION_H
#define ACTIONOPTION_H

#include <string>

namespace Domain {

class ActionOption {
public:
    ActionOption();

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

    std::string description() const;
    void setDescription( const std::string& description );

private:
    std::string _id;
    std::string _itemId;
    std::string _description;
    double _duration;
    int _minSkillLevel;
    int _experience;
};

} // namespace Domain

#endif // ACTIONOPTION_H
