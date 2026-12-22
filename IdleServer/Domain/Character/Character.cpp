#include "Character.h"

namespace Domain {

Character::Character() :
    _idCharacter( 0 ),
    _idUser( 0 ),
    _name( "" ),
    _idHub( "" ),
    _hubs(),
    _actions(),
    _appearance(),
    _belt(),
    _combat(),
    _effects(),
    _equipment(),
    _inventory(),
    _progression(),
    _skills(),
    _spells(),
    _vitals(),
    _wallet() {
}

Json::Value Character::toJson() {
    Json::Value values;
    values[ "idUser" ] = idUser();
    values[ "idCharacter" ] = idCharacter();
    values[ "name" ] = name();
    values[ "appearance" ] = _appearance.toJson();
    values[ "outfit" ] = _equipment.outfitToJson();
    return values;
}

int Character::idCharacter() const {
    return _idCharacter;
}

void Character::setIdCharacter( int idCharacter ) {
    _idCharacter = idCharacter;
}

int Character::idUser() const {
    return _idUser;
}

void Character::setIdUser( int idUser ) {
    _idUser = idUser;
}

std::string Character::name() const {
    return _name;
}

void Character::setName( const std::string& name ) {
    _name = name;
}

CharacterActions& Character::actions() {
    return _actions;
}

void Character::setActions( const CharacterActions& actions ) {
    _actions = actions;
}

CharacterAppearance& Character::appearance() {
    return _appearance;
}

void Character::setAppearance( const CharacterAppearance& appearance ) {
    _appearance = appearance;
}

CharacterBelt& Character::belt() {
    return _belt;
}

void Character::setBelt( const CharacterBelt& belt ) {
    _belt = belt;
}

CharacterCombat& Character::combat() {
    return _combat;
}

void Character::setCombat( const CharacterCombat& combat ) {
    _combat = combat;
}

CharacterEffects& Character::effects() {
    return _effects;
}

void Character::setEffects( const CharacterEffects& effects ) {
    _effects = effects;
}

CharacterEquipment& Character::equipment() {
    return _equipment;
}

void Character::setEquipment( const CharacterEquipment& equipment ) {
    _equipment = equipment;
}

CharacterInventory& Character::inventory() {
    return _inventory;
}

void Character::setInventory( const CharacterInventory& inventory ) {
    _inventory = inventory;
}

CharacterProgression& Character::progression() {
    return _progression;
}

void Character::setProgression( const CharacterProgression& progression ) {
    _progression = progression;
}

CharacterSkills& Character::skills() {
    return _skills;
}

void Character::setSkills( const CharacterSkills& skills ) {
    _skills = skills;
}

CharacterSpells& Character::spells() {
    return _spells;
}

void Character::setSpells( const CharacterSpells& spells ) {
    _spells = spells;
}

std::string Character::idHub() const {
    return _idHub;
}

void Character::setIdHub( const std::string& idHub ) {
    _idHub = idHub;
}

std::map<std::string, CharacterStage>& Character::hubs() {
    return _hubs;
}

void Character::setHubs( const std::map<std::string, CharacterStage>& hubs ) {
    _hubs = hubs;
}

CharacterStage& Character::stage() {
    CharacterStage& hubStage = _hubs[ _idHub ];
    hubStage.setIdHub( _idHub );
    return hubStage;
}

CharacterVitals& Character::vitals() {
    return _vitals;
}

void Character::setVitals( const CharacterVitals& vitals ) {
    _vitals = vitals;
}

CharacterWallet& Character::wallet() {
    return _wallet;
}

void Character::setWallet( const CharacterWallet& wallet ) {
    _wallet = wallet;
}

} // namespace Domain
