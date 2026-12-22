#ifndef ITEM_H
#define ITEM_H

#include <map>
#include <string>

#include <json/json.h>

#include <Domain/Skill/SkillType.h>

#include "ItemBonus.h"
#include "ItemCategory.h"
#include "ItemCombat.h"
#include "ItemEffect.h"

namespace Domain {

class Item {
public:
    Item();

    Json::Value toJson() const;

    std::string id() const;
    void setId( const std::string& id );

    std::string type() const;
    void setType( const std::string& type );

    std::string category() const;
    void setCategory( const std::string& category );

    const ItemCategory* categoryDefinition() const;
    void setCategoryDefinition( const ItemCategory* categoryDefinition );

    std::string name() const;
    void setName( const std::string& name );

    std::string description() const;
    void setDescription( const std::string& description );

    std::string icon() const;
    void setIcon( const std::string& icon );

    const std::map<std::string, std::string>& layers() const;
    void setLayers( const std::map<std::string, std::string>& layers );

    int price() const;
    void setPrice( int price );

    double attackSpeed() const;
    void setAttackSpeed( double attackSpeed );

    SkillType skill() const;
    void setSkill( SkillType skill );

    ItemBonus bonus() const;
    void setBonus( const ItemBonus& bonus );

    ItemCombat combat() const;
    void setCombat( const ItemCombat& combat );

    ItemEffect effect() const;
    void setEffect( const ItemEffect& effect );

private:
    std::string _id;
    std::string _type;
    std::string _category;
    const ItemCategory* _categoryDefinition;
    std::map<std::string, std::string> _layers;
    std::string _name;
    std::string _description;
    std::string _icon;
    double _attackSpeed;
    int _price;

    SkillType _skill;

    ItemBonus _bonus;
    ItemCombat _combat;
    ItemEffect _effect;
};

} // namespace Domain

#endif // ITEM_H
