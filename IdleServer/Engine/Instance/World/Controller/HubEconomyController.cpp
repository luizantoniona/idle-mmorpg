#include "HubEconomyController.h"

#include <algorithm>
#include <iostream>
#include <limits>

#include <Domain/Currency/CurrencyHelper.h>
#include <Engine/Manager/Item/ItemManager.h>
#include <Engine/Manager/Server/ServerConfigurationManager.h>
#include <Repository/World/HubStockRepository.h>
#include <Repository/World/HubTreasuryRepository.h>
#include <Shared/Commons/Singleton.h>

namespace {

const Domain::MerchantHotspot* merchantById( const Domain::Hub& hub, const std::string& idHotspot ) {
    for ( const auto& hotspot : hub.hotspots() ) {
        if ( hotspot->id() == idHotspot ) {
            return dynamic_cast<const Domain::MerchantHotspot*>( hotspot.get() );
        }
    }

    return nullptr;
}

bool hasMerchant( const Domain::Hub& hub ) {
    return std::any_of( hub.hotspots().begin(), hub.hotspots().end(), []( const auto& hotspot ) {
        return hotspot->type() == Domain::HotspotType::MERCHANT;
    } );
}

std::string baseCurrencyKey() {
    return Domain::CurrencyHelper::typeToString( Domain::CurrencyTypeEnum::BASE );
}

Domain::HubCost baseCost( int amount ) {
    Domain::HubCost cost;
    cost.setCurrency( Domain::CurrencyTypeEnum::BASE );
    cost.setAmount( amount );

    return cost;
}

} // namespace

namespace Engine {

HubEconomyController::HubEconomyController( Domain::World* world ) :
    _world( world ),
    _treasuries( Repository::HubTreasuryRepository().findAll() ),
    _stocks( Repository::HubStockRepository().findAll() ) {
    seedTreasuries();
}

void HubEconomyController::depositCosts( const std::string& idHub, const std::vector<Domain::HubCost>& costs ) {
    for ( const auto& cost : costs ) {
        if ( cost.isCurrency() && cost.amount() > 0 ) {
            _treasuries[ idHub ].deposit( Domain::CurrencyHelper::typeToString( cost.currency() ), cost.amount() );
        }
    }
}

void HubEconomyController::openMerchant( CharacterInstance* characterInstance, const Json::Value& payload ) {
    const Domain::Hub* hub = _world->hubById( characterInstance->character().idHub() );
    const Domain::MerchantHotspot* merchant = hub ? merchantById( *hub, payload[ "hotspot" ].asString() ) : nullptr;

    if ( merchant ) {
        sendMerchant( characterInstance, *hub, *merchant );
    }
}

void HubEconomyController::buyItem( CharacterInstance* characterInstance, const Json::Value& payload ) {
    const Domain::Hub* hub = _world->hubById( characterInstance->character().idHub() );
    const Domain::MerchantHotspot* merchant = hub ? merchantById( *hub, payload[ "hotspot" ].asString() ) : nullptr;
    const std::string idItem = payload[ "item" ].asString();
    const int amount = payload[ "amount" ].asInt();

    if ( !merchant || amount < 1 ) {
        return;
    }

    Domain::HubStock* extraStock = nullptr;

    if ( !merchant->sells( idItem ) ) {
        auto stockIterator = _stocks.find( hub->id() );

        if ( stockIterator == _stocks.end() || stockIterator->second.amount( idItem ) < amount ) {
            return;
        }

        extraStock = &stockIterator->second;
    }

    const Domain::Item* item = Commons::Singleton<Manager::ItemManager>::instance().itemById( idItem );

    if ( !item ) {
        return;
    }

    const long long total = static_cast<long long>( buyPrice( *item ) ) * amount;

    if ( total > ( std::numeric_limits<int>::max )() ) {
        return;
    }

    const std::vector<Domain::HubCost> costs = { baseCost( static_cast<int>( total ) ) };

    if ( !characterInstance->canPay( costs ) ) {
        return;
    }

    characterInstance->pay( costs );
    depositCosts( hub->id(), costs );

    if ( extraStock ) {
        extraStock->remove( idItem, amount );
    }

    Json::Value gained;
    gained[ "item" ] = idItem;
    gained[ "amount" ] = amount;
    characterInstance->publishEvent( CharacterEventType::ITEM_GAINED, gained );

    sendMerchant( characterInstance, *hub, *merchant );
}

void HubEconomyController::sellItem( CharacterInstance* characterInstance, const Json::Value& payload ) {
    const Domain::Hub* hub = _world->hubById( characterInstance->character().idHub() );
    const Domain::MerchantHotspot* merchant = hub ? merchantById( *hub, payload[ "hotspot" ].asString() ) : nullptr;
    const std::string idItem = payload[ "item" ].asString();
    const int amount = payload[ "amount" ].asInt();

    if ( !merchant || amount < 1 || merchant->sells( idItem ) ) {
        return;
    }

    const Domain::Item* item = Commons::Singleton<Manager::ItemManager>::instance().itemById( idItem );

    if ( !item || item->price() <= 0 || !characterInstance->character().inventory().hasItem( idItem, amount ) ) {
        return;
    }

    const long long total = static_cast<long long>( item->price() ) * amount;

    if ( total > ( std::numeric_limits<int>::max )() ) {
        return;
    }

    auto treasuryIterator = _treasuries.find( hub->id() );

    if ( treasuryIterator == _treasuries.end() || !treasuryIterator->second.withdraw( baseCurrencyKey(), static_cast<int>( total ) ) ) {
        return;
    }

    _stocks[ hub->id() ].add( idItem, amount );

    Json::Value consumed;
    consumed[ "item" ] = idItem;
    consumed[ "amount" ] = amount;
    characterInstance->publishEvent( CharacterEventType::ITEM_CONSUMED, consumed );

    Json::Value paid;
    paid[ "type" ] = baseCurrencyKey();
    paid[ "amount" ] = static_cast<int>( total );
    characterInstance->publishEvent( CharacterEventType::CURRENCY_GAINED, paid );

    sendMerchant( characterInstance, *hub, *merchant );
}

void HubEconomyController::save() {
    for ( auto& [ idHub, treasury ] : _treasuries ) {
        if ( !treasury.changed() ) {
            continue;
        }

        if ( Repository::HubTreasuryRepository().updateTreasury( idHub, treasury ) ) {
            treasury.markSaved();

        } else {
            std::cerr << "HubEconomyController::save [SQL ERROR] treasury of hub " << idHub << " was NOT saved" << std::endl;
        }
    }

    for ( auto& [ idHub, stock ] : _stocks ) {
        if ( !stock.changed() ) {
            continue;
        }

        if ( Repository::HubStockRepository().updateStock( idHub, stock ) ) {
            stock.markSaved();

        } else {
            std::cerr << "HubEconomyController::save [SQL ERROR] stock of hub " << idHub << " was NOT saved" << std::endl;
        }
    }
}

void HubEconomyController::seedTreasuries() {
    const auto& initial = Commons::Singleton<Manager::ServerConfigurationManager>::instance().economy().treasuryInitial();

    if ( initial.empty() || !_world ) {
        return;
    }

    for ( const auto& hub : _world->hubs() ) {
        if ( !hasMerchant( *hub ) ) {
            continue;
        }

        Domain::HubTreasury& treasury = _treasuries[ hub->id() ];

        if ( !treasury.balances().empty() ) {
            continue;
        }

        for ( const auto& amount : initial ) {
            treasury.seed( Domain::CurrencyHelper::typeToString( amount.currency() ), amount.amount() );
        }
    }

    save();
}

int HubEconomyController::buyPrice( const Domain::Item& item ) const {
    const long long markedUp = static_cast<long long>( item.price() ) * ( 100 + Commons::Singleton<Manager::ServerConfigurationManager>::instance().economy().merchantMarkupPercent() );
    const long long rounded = ( markedUp + 99 ) / 100;

    return static_cast<int>( ( std::min )( rounded, static_cast<long long>( ( std::numeric_limits<int>::max )() ) ) );
}

Json::Value HubEconomyController::merchantJson( const Domain::Hub& hub, const Domain::MerchantHotspot& merchant ) const {
    const auto& itemManager = Commons::Singleton<Manager::ItemManager>::instance();

    Json::Value stockJson( Json::arrayValue );

    for ( const std::string& idItem : merchant.stock() ) {
        const Domain::Item* item = itemManager.itemById( idItem );

        if ( !item ) {
            continue;
        }

        Json::Value entryJson;
        entryJson[ "item" ] = item->toJson();
        entryJson[ "cost" ] = baseCost( buyPrice( *item ) ).toJson();
        stockJson.append( entryJson );
    }

    auto stockIterator = _stocks.find( hub.id() );

    if ( stockIterator != _stocks.end() ) {
        for ( const auto& [ idItem, amount ] : stockIterator->second.items() ) {
            const Domain::Item* item = itemManager.itemById( idItem );

            if ( amount <= 0 || !item || merchant.sells( idItem ) ) {
                continue;
            }

            Json::Value entryJson;
            entryJson[ "item" ] = item->toJson();
            entryJson[ "cost" ] = baseCost( buyPrice( *item ) ).toJson();
            entryJson[ "amount" ] = amount;
            stockJson.append( entryJson );
        }
    }

    auto treasuryIterator = _treasuries.find( hub.id() );

    Json::Value json;
    json[ "hotspot" ] = merchant.id();
    json[ "stock" ] = stockJson;
    json[ "treasury" ] = treasuryIterator != _treasuries.end() ? treasuryIterator->second.balance( baseCurrencyKey() ) : 0;

    return json;
}

void HubEconomyController::sendMerchant( CharacterInstance* characterInstance, const Domain::Hub& hub, const Domain::MerchantHotspot& merchant ) const {
    characterInstance->sendMessage( MessageSenderType::MERCHANT, merchantJson( hub, merchant ) );
}

} // namespace Engine
