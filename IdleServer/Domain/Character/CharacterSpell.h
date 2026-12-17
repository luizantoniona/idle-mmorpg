#ifndef CHARACTERSPELL_H
#define CHARACTERSPELL_H

#include <string>

#include <json/json.h>

#include <Domain/Spell/Spell.h>

namespace Domain {

class CharacterSpell {
public:
    CharacterSpell();

    Json::Value toJson() const;

    std::string id() const;
    void setId( const std::string& id );

    int count() const;
    void setCount( int count );

    int cooldownTicks() const;
    void setCooldownTicks( int cooldownTicks );

    Spell* spell() const;
    void setSpell( Spell* spell );

    bool isReady() const;

private:
    std::string _id;
    Spell* _spell;
    int _count;
    int _cooldownTicks;
};

} // namespace Domain

#endif // CHARACTERSPELL_H
