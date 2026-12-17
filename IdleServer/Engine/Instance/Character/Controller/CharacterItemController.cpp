#include "CharacterItemController.h"

namespace Engine {

CharacterItemController::CharacterItemController( CharacterEventBus& eventBus, CharacterMessageSender& messageSender,
                                                  Domain::Character& character,
                                                  Manager::ItemManager& itemManager ) :
    CharacterController( eventBus, messageSender ),
    _characterEquipment( character.equipment() ),
    _characterInventory( character.inventory() ),
    _characterWallet( character.wallet() ),
    _itemManager( itemManager ) {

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
    for ( const auto& cost : costs ) {
        if ( cost.id() == "coin_copper" ) {
            if ( _characterWallet.copper() < cost.amount() ) {
                return false;
            }

        } else if ( cost.id() == "coin_silver" ) {
            if ( _characterWallet.silver() < cost.amount() ) {
                return false;
            }

        } else if ( cost.id() == "coin_gold" ) {
            if ( _characterWallet.gold() < cost.amount() ) {
                return false;
            }

        } else if ( !_characterInventory.hasItem( cost.id(), cost.amount() ) ) {
            return false;
        }
    }

    return true;
}

void CharacterItemController::pay( const std::vector<Domain::HubCost>& costs ) {
    bool walletChanged = false;
    bool inventoryChanged = false;

    for ( const auto& cost : costs ) {
        if ( cost.id() == "coin_copper" ) {
            _characterWallet.setCopper( _characterWallet.copper() - cost.amount() );
            walletChanged = true;

        } else if ( cost.id() == "coin_silver" ) {
            _characterWallet.setSilver( _characterWallet.silver() - cost.amount() );
            walletChanged = true;

        } else if ( cost.id() == "coin_gold" ) {
            _characterWallet.setGold( _characterWallet.gold() - cost.amount() );
            walletChanged = true;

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

    auto* equipmentSlot = resolveSlot( slotId );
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

void CharacterItemController::onItemGained( const CharacterEvent& event ) {
    const Json::Value& payload = event.payload();
    if ( !payload.isMember( "item" ) || !payload.isMember( "amount" ) ) {
        return;
    }

    const std::string itemId = payload[ "item" ].asString();
    const int amount = payload[ "amount" ].asInt();

    if ( itemId == "coin_copper" ) {
        _characterWallet.setCopper( _characterWallet.copper() + amount );
        _messageSender.sendMessage( MessageSenderType::CHARACTER_WALLET, _characterWallet.toJson() );
        return;

    } else if ( itemId == "coin_silver" ) {
        _characterWallet.setSilver( _characterWallet.silver() + amount );
        _messageSender.sendMessage( MessageSenderType::CHARACTER_WALLET, _characterWallet.toJson() );
        return;

    } else if ( itemId == "coin_gold" ) {
        _characterWallet.setGold( _characterWallet.gold() + amount );
        _messageSender.sendMessage( MessageSenderType::CHARACTER_WALLET, _characterWallet.toJson() );
        return;
    }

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

Domain::CharacterEquipmentItem* CharacterItemController::resolveSlot( const std::string& slot ) {
    if ( slot == "HELMET" ) {
        return &_characterEquipment.helmet();
    }
    if ( slot == "ARMOR" ) {
        return &_characterEquipment.armor();
    }
    if ( slot == "LEG" ) {
        return &_characterEquipment.leg();
    }
    if ( slot == "BOOT" ) {
        return &_characterEquipment.boot();
    }
    if ( slot == "WEAPON" ) {
        return &_characterEquipment.weapon();
    }
    if ( slot == "OFFHAND" ) {
        return &_characterEquipment.offhand();
    }
    if ( slot == "AMULET" ) {
        return &_characterEquipment.amulet();
    }
    if ( slot == "RING" ) {
        return &_characterEquipment.ring();
    }

    return nullptr;
}

} // namespace Engine
