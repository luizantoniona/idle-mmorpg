#ifndef CREATURE_H
#define CREATURE_H

#include <string>
#include <vector>

#include "CreatureArt.h"
#include "CreatureLoot.h"
#include "CreatureVitals.h"

#include "CreatureCombat.h"

namespace Domain {

class Creature {
public:
    Creature();

    std::string id() const;
    void setId( const std::string& id );

    std::string race() const;
    void setRace( const std::string& race );

    std::string size() const;
    void setSize( const std::string& size );

    std::string name() const;
    void setName( const std::string& name );

    std::string description() const;
    void setDescription( const std::string& description );

    CreatureArt& art();
    const CreatureArt& art() const;

    int experience() const;
    void setExperience( int experience );

    CreatureVitals& vitals();
    void setVitals( const CreatureVitals& vitals );

    std::vector<CreatureLoot> loot() const;
    void setLoot( const std::vector<CreatureLoot>& loot );
    void addLoot( const CreatureLoot& loot );

    // --- Runtime Data
    int combatId() const;
    void setCombatId( int combatId );

    CreatureCombat& combat();
    void setAction( const CreatureCombat& combat );

private:
    std::string _id;
    std::string _race;
    std::string _size;
    std::string _name;
    std::string _description;
    int _experience;

    CreatureArt _art;
    CreatureVitals _vitals;
    std::vector<CreatureLoot> _loot;

    // --- Runtime Data
    int _combatId;
    CreatureCombat _combat;
};

} // namespace Domain

#endif // CREATURE_H
