#ifndef CHARACTER_H
#define CHARACTER_H

#include <map>
#include <string>

#include <json/json.h>

#include "CharacterActions.h"
#include "CharacterAppearance.h"
#include "CharacterBelt.h"
#include "CharacterCombat.h"
#include "CharacterEffects.h"
#include "CharacterEquipment.h"
#include "CharacterInventory.h"
#include "CharacterProgression.h"
#include "CharacterSkills.h"
#include "CharacterSpells.h"
#include "CharacterStage.h"
#include "CharacterVitals.h"
#include "CharacterWallet.h"

namespace Domain {

class Character {
public:
    Character();

    Json::Value toJson();

    int idCharacter() const;
    void setIdCharacter( int idCharacter );

    int idUser() const;
    void setIdUser( int idUser );

    std::string name() const;
    void setName( const std::string& name );

    CharacterActions& actions();
    void setActions( const CharacterActions& actions );

    CharacterAppearance& appearance();
    void setAppearance( const CharacterAppearance& appearance );

    CharacterBelt& belt();
    void setBelt( const CharacterBelt& belt );

    CharacterCombat& combat();
    void setCombat( const CharacterCombat& combat );

    CharacterEffects& effects();
    void setEffects( const CharacterEffects& effects );

    CharacterEquipment& equipment();
    void setEquipment( const CharacterEquipment& equipment );

    CharacterInventory& inventory();
    void setInventory( const CharacterInventory& inventory );

    CharacterProgression& progression();
    void setProgression( const CharacterProgression& progression );

    CharacterSkills& skills();
    void setSkills( const CharacterSkills& skills );

    CharacterSpells& spells();
    void setSpells( const CharacterSpells& spells );

    std::string idHub() const;
    void setIdHub( const std::string& idHub );

    std::map<std::string, CharacterStage>& hubs();
    void setHubs( const std::map<std::string, CharacterStage>& hubs );

    CharacterStage& stage();

    CharacterVitals& vitals();
    void setVitals( const CharacterVitals& vitals );

    CharacterWallet& wallet();
    void setWallet( const CharacterWallet& wallet );

private:
    int _idCharacter;
    int _idUser;
    std::string _name;
    std::string _idHub;
    std::map<std::string, CharacterStage> _hubs;

    CharacterActions _actions;
    CharacterAppearance _appearance;
    CharacterBelt _belt;
    CharacterCombat _combat;
    CharacterEffects _effects;
    CharacterEquipment _equipment;
    CharacterInventory _inventory;
    CharacterProgression _progression;
    CharacterSkills _skills;
    CharacterSpells _spells;
    CharacterVitals _vitals;
    CharacterWallet _wallet;
};

} // namespace Domain

#endif // CHARACTER_H
