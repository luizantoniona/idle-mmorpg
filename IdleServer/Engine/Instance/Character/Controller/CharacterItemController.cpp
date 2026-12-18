#include "CharacterItemController.h"

#include <map>

#include <Domain/Currency/CurrencyHelper.h>

namespace Engine {

CharacterItemController::CharacterItemController( CharacterEventBus& eventBus, CharacterMessageSender& messageSender,
                                                  Domain::Character& character,
                                                  Manager::ItemManager& itemManager ) :
    CharacterController( eventBus, messageSender ),
    _characterEquipment( character.equipment() ),
    _characterInventory( character.inventory() ),
    _characterWallet( character.wallet() ),
    _itemManager( itemManager ) {

    _eventBus.subscribe( CharacterEventType::CURRENCY_GAINED, [ this ]( const CharacterEvent& event ) {
        onCurrencyGained( event );
    } );

    _eventBus.subscribe( CharacterEventType::ITEM_GAINED, [ this ]( const CharacterEvent& event ) {
        onItemGained( event );
    } );

    _eventBus.subscribe( CharacterEventType::ITEM_CONSUMED, [ this ]( const CharacterEvent& event ) {
        onItemConsumed( event );
    } );
}

void CharacterItemController::onEnterWorld() {
    resolveInventory();
    resolveEquipment();

    _messageSender.sendMessage( MessageSenderType::CHARACTER_INVENTORY, _characterInventory.toJson() );

    sendEquipment();

    _messageSender.sendMessage( MessageSenderType::CHARACTER_WALLET, _characterWallet.toJson() );

    Json::Value payload;
    _eventBus.publish( CharacterEvent( CharacterEventType::ITEM_EQUIPPED, payload ) );
}

void CharacterItemController::onLeaveWorld() {
}

void CharacterItemController::onTick() {
}

void CharacterItemController::handleMessage( MessageReceiverType type, const Json::Value& payload ) {
    switch ( type ) {
    case MessageReceiverType::CHARACTER_ITEM_EQUIP:
        handleEquip( payload );
        break;

    case MessageReceiverType::CHARACTER_ITEM_USE:
        handleUseItem( payload );
        break;

    default:
        break;
    }
}

bool CharacterItemController::canPay( const std::vector<Domain::HubCost>& costs ) {
    std::map<std::string, int> currencyCosts;

    for ( const auto& cost : costs ) {
        if ( cost.isCurrency() ) {
            currencyCosts[ Domain::CurrencyHelper::typeToString( cost.currency() ) ] += cost.amount();

        } else if ( !_characterInventory.hasItem( cost.id(), cost.amount() ) ) {
            return false;
        }
    }

    for ( const auto& [ currencyType, amount ] : currencyCosts ) {
        if ( !_characterWallet.canAfford( currencyType, amount ) ) {
            return false;
        }
    }

    return true;
}

void CharacterItemController::pay( const std::vector<Domain::HubCost>& costs ) {
    bool walletChanged = false;
    bool inventoryChanged = false;

    for ( const auto& cost : costs ) {
        if ( cost.isCurrency() ) {
            walletChanged |= cost.amount() > 0 && _characterWallet.withdraw( Domain::CurrencyHelper::typeToString( cost.currency() ), cost.amount() );

        } else {
            _characterInventory.removeItem( cost.id(), cost.amount() );
            inventoryChanged = true;
        }
    }

    if ( walletChanged ) {
        _messageSender.sendMessage( MessageSenderType::CHARACTER_WALLET, _characterWallet.toJson() );
    }

    if ( inventoryChanged ) {
        sendInventory();
    }
}

void CharacterItemController::handleEquip( const Json::Value& payload ) {
    std::string itemId = payload[ "item" ].asString();
    std::string slotId = payload[ "slot" ].asString();

    auto* equipmentSlot = _characterEquipment.slotById( slotId );
    if ( !equipmentSlot ) {
        return;
    }

    if ( itemId.empty() ) {
        if ( !equipmentSlot->id().empty() ) {
            std::string oldItemId = equipmentSlot->id();

            _characterInventory.addItem( oldItemId, 1 );

            auto* inventoryItem = _characterInventory.itemById( oldItemId );
            if ( inventoryItem ) {

                const Domain::Item* item = _itemManager.itemById( oldItemId );
                if ( item ) {
                    inventoryItem->setItem( item );
                }
            }
        }

        equipmentSlot->setId( "" );
        equipmentSlot->setItem( nullptr );

    } else {
        auto* inventoryItem = _characterInventory.itemById( itemId );
        if ( !inventoryItem ) {
            return;
        }

        const Domain::Item* item = inventoryItem->item();
        if ( !item ) {
            return;
        }

        if ( equipmentSlot->id() == itemId ) {
            return;
        }

        const Domain::EquipmentSlot* slotDefinition = _itemManager.slotById( slotId );

        if ( !slotDefinition || !slotDefinition->accepts( item->category() ) ) {
            return;
        }

        if ( !equipmentSlot->id().empty() ) {
            _characterInventory.addItem( equipmentSlot->id(), 1 );
        }

        if ( !_characterInventory.removeItem( itemId, 1 ) ) {
            return;
        }

        equipmentSlot->setId( itemId );
        equipmentSlot->setItem( item );
    }

    sendInventory();

    sendEquipment();

    Json::Value eventPayload;
    _eventBus.publish( CharacterEvent( CharacterEventType::ITEM_EQUIPPED, eventPayload ) );
}

void CharacterItemController::handleUseItem( const Json::Value& payload ) {
    std::string itemId = payload[ "item" ].asString();

    auto* inventoryItem = _characterInventory.itemById( itemId );
    if ( !inventoryItem ) {
        return;
    }

    const Domain::Item* item = inventoryItem->item();
    if ( !item ) {
        return;
    }

    if ( !item->categoryDefinition() || !item->categoryDefinition()->usable() ) {
        return;
    }

    _characterInventory.removeItem( itemId, 1 );

    Json::Value eventPayload;
    eventPayload[ "item" ] = itemId;
    _eventBus.publish( CharacterEvent( CharacterEventType::EFFECT_APPLY, eventPayload ) );

    sendInventory();
}

void CharacterItemController::onCurrencyGained( const CharacterEvent& event ) {
    const Json::Value& payload = event.payload();
    if ( !payload.isMember( "type" ) || !payload.isMember( "amount" ) ) {
        return;
    }

    const std::string currencyType = payload[ "type" ].asString();
    const int amount = payload[ "amount" ].asInt();

    if ( Domain::CurrencyHelper::stringToType( currencyType ) == Domain::CurrencyTypeEnum::UNKNOWN || amount <= 0 ) {
        return;
    }

    _characterWallet.deposit( currencyType, amount );
    _messageSender.sendMessage( MessageSenderType::CHARACTER_WALLET, _characterWallet.toJson() );
}

void CharacterItemController::onItemGained( const CharacterEvent& event ) {
    const Json::Value& payload = event.payload();
    if ( !payload.isMember( "item" ) || !payload.isMember( "amount" ) ) {
        return;
    }

    const std::string itemId = payload[ "item" ].asString();
    const int amount = payload[ "amount" ].asInt();

    const Domain::Item* item = _itemManager.itemById( itemId );
    if ( !item ) {
        return;
    }

    _characterInventory.addItem( itemId, amount );

    auto* inventoryItem = _characterInventory.itemById( itemId );
    if ( inventoryItem ) {
        inventoryItem->setItem( item );
    }

    sendInventory();
}

void CharacterItemController::onItemConsumed( const CharacterEvent& event ) {
    const Json::Value& payload = event.payload();
    if ( !payload.isMember( "item" ) || !payload.isMember( "amount" ) ) {
        return;
    }

    if ( _characterInventory.removeItem( payload[ "item" ].asString(), payload[ "amount" ].asInt() ) ) {
        sendInventory();
    }
}

void CharacterItemController::sendInventory() {
    _messageSender.sendMessage( MessageSenderType::CHARACTER_INVENTORY, _characterInventory.toJson() );

    _eventBus.publish( CharacterEvent( CharacterEventType::INVENTORY_CHANGED, Json::Value() ) );
}

void CharacterItemController::sendEquipment() {
    Json::Value payload = _characterEquipment.toJson();

    Json::Value slotsJson( Json::arrayValue );

    for ( const auto& slot : _itemManager.slots() ) {
        slotsJson.append( slot.toJson() );
    }

    payload[ "equipment" ][ "slots" ] = slotsJson;

    _messageSender.sendMessage( MessageSenderType::CHARACTER_EQUIPMENT, payload );
}

void CharacterItemController::resolveInventory() {
    for ( auto& item : _characterInventory.items() ) {
        resolveItem( item );
    }
}

void CharacterItemController::resolveItem( Domain::CharacterInventoryItem& item ) {
    if ( item.id().empty() ) {
        return;
    }

    const Domain::Item* itemPointer = _itemManager.itemById( item.id() );
    if ( !itemPointer ) {
        return;
    }

    item.setItem( itemPointer );
}

void CharacterItemController::resolveEquipment() {
    resolveItem( _characterEquipment.helmet() );
    resolveItem( _characterEquipment.armor() );
    resolveItem( _characterEquipment.leg() );
    resolveItem( _characterEquipment.boot() );
    resolveItem( _characterEquipment.weapon() );
    resolveItem( _characterEquipment.offhand() );
    resolveItem( _characterEquipment.amulet() );
    resolveItem( _characterEquipment.ring() );
}

void CharacterItemController::resolveItem( Domain::CharacterEquipmentItem& item ) {
    if ( item.id().empty() ) {
        return;
    }

    const Domain::Item* itemPointer = _itemManager.itemById( item.id() );
    if ( !itemPointer ) {
        return;
    }

    item.setItem( itemPointer );
}

} // namespace Engine
