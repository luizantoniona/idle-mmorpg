#include "Creature.h"

namespace Domain {

Creature::Creature() :
    _id( "" ),
    _race( "" ),
    _size( "" ),
    _name( "" ),
    _description( "" ),
    _experience( 0 ),
    _art(),
    _vitals(),
    _loot(),
    // --- Runtime Data
    _combatId( 0 ),
    _combat() {
}

std::string Creature::id() const {
    return _id;
}

void Creature::setId( const std::string& id ) {
    _id = id;
}

std::string Creature::race() const {
    return _race;
}

void Creature::setRace( const std::string& race ) {
    _race = race;
}

std::string Creature::size() const {
    return _size;
}

void Creature::setSize( const std::string& size ) {
    _size = size;
}

std::string Creature::name() const {
    return _name;
}

void Creature::setName( const std::string& name ) {
    _name = name;
}

std::string Creature::description() const {
    return _description;
}

void Creature::setDescription( const std::string& description ) {
    _description = description;
}

CreatureArt& Creature::art() {
    return _art;
}

const CreatureArt& Creature::art() const {
    return _art;
}

int Creature::experience() const {
    return _experience;
}

void Creature::setExperience( int experience ) {
    _experience = experience;
}

CreatureVitals& Creature::vitals() {
    return _vitals;
}

void Creature::setVitals( const CreatureVitals& vitals ) {
    _vitals = vitals;
}

std::vector<CreatureLoot> Creature::loot() const {
    return _loot;
}

void Creature::setLoot( const std::vector<CreatureLoot>& loot ) {
    _loot = loot;
}

void Creature::addLoot( const CreatureLoot& loot ) {
    _loot.push_back( loot );
}

int Creature::combatId() const {
    return _combatId;
}

void Creature::setCombatId( int combatId ) {
    _combatId = combatId;
}

CreatureCombat& Creature::combat() {
    return _combat;
}

void Creature::setAction( const CreatureCombat& combat ) {
    _combat = combat;
}

} // namespace Domain
