#ifndef ITEMCATEGORY_H
#define ITEMCATEGORY_H

#include <string>

#include <Domain/Skill/SkillType.h>

namespace Domain {

class ItemCategory {
public:
    ItemCategory();

    std::string id() const;
    void setId( const std::string& id );

    std::string slot() const;
    void setSlot( const std::string& slot );

    SkillType skill() const;
    void setSkill( SkillType skill );

    double attackSpeed() const;
    void setAttackSpeed( double attackSpeed );

    bool blocks() const;
    void setBlocks( bool blocks );

    bool usable() const;
    void setUsable( bool usable );

private:
    std::string _id;
    std::string _slot;
    double _attackSpeed;
    SkillType _skill;
    bool _blocks;
    bool _usable;
};

} // namespace Domain

#endif // ITEMCATEGORY_H
