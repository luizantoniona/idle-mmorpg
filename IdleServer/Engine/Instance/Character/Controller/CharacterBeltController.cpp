#include "CharacterBeltController.h"

#include <cmath>

namespace Engine {

CharacterBeltController::CharacterBeltController( CharacterEventBus& eventBus, CharacterMessageSender& messageSender,
                                                  Domain::Character& character,
                                                  Manager::ItemManager& itemManager,
                                                  const Domain::CharactersConfiguration& charactersConfiguration,
                                                  const Domain::ServerConfiguration& serverConfiguration ) :
    CharacterController( eventBus, messageSender ),
    _belt( character.belt() ),
    _inventory( character.inventory() ),
    _itemManager( itemManager ),
    _charactersConfiguration( charactersConfiguration ),
    _tickRate( serverConfiguration.tickRate() ) {

    _belt.resize( _charactersConfiguration.beltSlots() );
}

void CharacterBeltController::onEnterWorld() {
    for ( int slot = 0; slot < _belt.size(); ++slot ) {
        if ( !_belt.item( slot ).empty() && !usableItem( _belt.item( slot ) ) ) {
            _belt.setItem( slot, "" );
        }
    }

    sendBelt();
}

void CharacterBeltController::onLeaveWorld() {
}

void CharacterBeltController::onTick() {
    bool cooldownEnded = false;

    for ( int slot = 0; slot < _belt.size(); ++slot ) {
        if ( _belt.cooldown( slot ) <= 0 ) {
            continue;
        }

        _belt.setCooldown( slot, _belt.cooldown( slot ) - 1 );
        cooldownEnded |= _belt.cooldown( slot ) == 0;
    }

    if ( cooldownEnded ) {
        sendBelt();
    }
}

void CharacterBeltController::handleMessage( MessageReceiverType type, const Json::Value& payload ) {
    switch ( type ) {
    case MessageReceiverType::CHARACTER_BELT_SET:
        handleSet( payload );
        break;

    case MessageReceiverType::CHARACTER_BELT_USE:
        handleUse( payload );
        break;

    default:
        break;
    }
}

void CharacterBeltController::handleSet( const Json::Value& payload ) {
    const int slot = payload[ "slot" ].asInt();
    const std::string idItem = payload[ "item" ].asString();

    if ( !_belt.isValidSlot( slot ) ) {
        return;
    }

    if ( idItem.empty() ) {
        _belt.setItem( slot, "" );

    } else {
        if ( !usableItem( idItem ) || !_inventory.hasItem( idItem, 1 ) ) {
            return;
        }

        _belt.clearItem( idItem );
        _belt.setItem( slot, idItem );
    }

    sendBelt();
}

void CharacterBeltController::handleUse( const Json::Value& payload ) {
    const int slot = payload[ "slot" ].asInt();

    if ( !_belt.isValidSlot( slot ) || _belt.cooldown( slot ) > 0 ) {
        return;
    }

    const std::string idItem = _belt.item( slot );

    if ( idItem.empty() || !usableItem( idItem ) || !_inventory.hasItem( idItem, 1 ) ) {
        return;
    }

    _belt.setCooldown( slot, cooldownInTicks() );

    Json::Value consumedPayload;
    consumedPayload[ "item" ] = idItem;
    consumedPayload[ "amount" ] = 1;
    _eventBus.publish( CharacterEvent( CharacterEventType::ITEM_CONSUMED, consumedPayload ) );

    Json::Value effectPayload;
    effectPayload[ "item" ] = idItem;
    _eventBus.publish( CharacterEvent( CharacterEventType::EFFECT_APPLY, effectPayload ) );

    sendBelt();
}

const Domain::Item* CharacterBeltController::usableItem( const std::string& idItem ) const {
    const Domain::Item* item = _itemManager.itemById( idItem );

    if ( !item || !item->categoryDefinition() || !item->categoryDefinition()->usable() ) {
        return nullptr;
    }

    return item;
}

int CharacterBeltController::cooldownInTicks() const {
    return static_cast<int>( std::lround( _charactersConfiguration.beltCooldownSeconds() * _tickRate ) );
}

void CharacterBeltController::sendBelt() {
    Json::Value slotsJson( Json::arrayValue );

    for ( int slot = 0; slot < _belt.size(); ++slot ) {
        Json::Value slotJson;
        slotJson[ "item" ] = _belt.item( slot );
        slotJson[ "cooldown" ] = static_cast<double>( _belt.cooldown( slot ) ) / _tickRate;

        const Domain::Item* item = _belt.item( slot ).empty() ? nullptr : _itemManager.itemById( _belt.item( slot ) );
        if ( item ) {
            slotJson[ "name" ] = item->name();
            slotJson[ "icon" ] = item->icon();
        }

        slotsJson.append( slotJson );
    }

    Json::Value payload;
    payload[ "belt" ][ "cooldownSeconds" ] = _charactersConfiguration.beltCooldownSeconds();
    payload[ "belt" ][ "slots" ] = slotsJson;

    _messageSender.sendMessage( MessageSenderType::CHARACTER_BELT, payload );
}

} // namespace Engine
