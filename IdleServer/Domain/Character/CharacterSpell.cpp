#include "CharacterSpell.h"

#include <Domain/Skill/SkillHelper.h>

namespace Domain {

CharacterSpell::CharacterSpell() :
    _id( "" ),
    _spell( nullptr ),
    _count( 0 ),
    _cooldownTicks( 0 ) {
}

Json::Value CharacterSpell::toJson() const {
    Json::Value values;
    values[ "id" ] = id();
    values[ "count" ] = count();
    if ( spell() ) {
        values[ "name" ] = spell()->name();
        values[ "description" ] = spell()->description();
        values[ "icon" ] = spell()->icon();
        values[ "type" ] = spell()->type();
        values[ "manaCost" ] = spell()->manaCost();
        values[ "cooldown" ] = cooldownTicks();
        values[ "skill" ] = SkillHelper::typeToString( spell()->skill() );
        values[ "minSkillLevel" ] = spell()->minSkillLevel();
    }
    return values;
}

std::string CharacterSpell::id() const {
    return _id;
}

void CharacterSpell::setId( const std::string& id ) {
    _id = id;
}

int CharacterSpell::count() const {
    return _count;
}

void CharacterSpell::setCount( int count ) {
    _count = count;
}

int CharacterSpell::cooldownTicks() const {
    return _cooldownTicks;
}

void CharacterSpell::setCooldownTicks( int cooldownTicks ) {
    _cooldownTicks = cooldownTicks;
}

Spell* CharacterSpell::spell() const {
    return _spell;
}

void CharacterSpell::setSpell( Spell* spell ) {
    _spell = spell;
}

bool CharacterSpell::isReady() const {
    return _spell && _count >= _cooldownTicks;
}

} // namespace Domain
