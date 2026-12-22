#include "ServerConfigurationFactory.h"

#include <iostream>

#include <Domain/Currency/CurrencyHelper.h>

namespace Manager {

Domain::ServerConfiguration ServerConfigurationFactory::createServer( const Json::Value& configurationJson ) {
    Domain::ServerConfiguration server;
    const Json::Value& serverJson = configurationJson[ "server" ];

    server.setLogo( serverJson[ "logo" ].asString() );
    server.setIcon( serverJson.get( "icon", server.logo() ).asString() );
    server.setTickRate( serverJson.get( "tickRate", server.tickRate() ).asInt() );
    server.setThreadPool( serverJson.get( "threadPool", server.threadPool() ).asInt() );

    return server;
}

Domain::CharactersConfiguration ServerConfigurationFactory::createCharacters( const Json::Value& configurationJson ) {
    Domain::CharactersConfiguration characters;
    const Json::Value& charactersJson = configurationJson[ "characters" ];
    const Json::Value& startJson = charactersJson[ "start" ];

    characters.setStartHub( startJson[ "hub" ].asString() );

    for ( const Json::Value& equipmentJson : startJson[ "equipment" ] ) {
        characters.addStartEquipment( equipmentJson.asString() );
    }

    for ( const Json::Value& itemJson : startJson[ "items" ] ) {
        const int amount = itemJson.get( "amount", 1 ).asInt();

        if ( itemJson[ "id" ].asString().empty() || amount < 1 ) {
            std::cerr << "ServerConfigurationFactory::createCharacters [INVALID STARTING ITEM] '" << itemJson[ "id" ].asString() << "' (needs an id and an amount of at least 1)" << std::endl;
            continue;
        }

        characters.addStartItem( itemJson[ "id" ].asString(), amount );
    }

    characters.setBaseExperience( charactersJson[ "progression" ][ "baseExperience" ].asDouble() );
    characters.setGrowthRate( charactersJson[ "progression" ][ "growthRate" ].asDouble() );

    const Json::Value& levelUpJson = charactersJson[ "levelUp" ];

    characters.setHealthPerLevel( levelUpJson.get( "health", characters.healthPerLevel() ).asInt() );
    characters.setManaPerLevel( levelUpJson.get( "mana", characters.manaPerLevel() ).asInt() );
    characters.setStaminaPerLevel( levelUpJson.get( "stamina", characters.staminaPerLevel() ).asInt() );

    const Json::Value& beltJson = charactersJson[ "belt" ];

    characters.setBeltSlots( beltJson.get( "slots", characters.beltSlots() ).asInt() );
    characters.setBeltCooldownSeconds( beltJson.get( "cooldownSeconds", characters.beltCooldownSeconds() ).asDouble() );

    if ( characters.beltSlots() < 0 || characters.beltCooldownSeconds() < 0.0 ) {
        std::cerr << "ServerConfigurationFactory::createCharacters [INVALID BELT] slots and cooldownSeconds cannot be negative, using the defaults" << std::endl;
        const Domain::CharactersConfiguration defaults;
        characters.setBeltSlots( defaults.beltSlots() );
        characters.setBeltCooldownSeconds( defaults.beltCooldownSeconds() );
    }

    return characters;
}

Domain::CombatConfiguration ServerConfigurationFactory::createCombat( const Json::Value& configurationJson ) {
    Domain::CombatConfiguration combat;

    combat.setRestSeconds( configurationJson[ "combat" ].get( "restSeconds", combat.restSeconds() ).asDouble() );

    return combat;
}

Domain::EconomyConfiguration ServerConfigurationFactory::createEconomy( const Json::Value& configurationJson ) {
    Domain::EconomyConfiguration economy;
    const Json::Value& economyJson = configurationJson[ "economy" ];

    // --- Currencies ---
    for ( const Json::Value& currencyJson : economyJson[ "currencies" ] ) {
        Domain::Currency currency;
        currency.setType( Domain::CurrencyHelper::stringToType( currencyJson.get( "type", "" ).asString() ) );
        currency.setName( currencyJson.get( "name", Domain::CurrencyHelper::typeToString( currency.type() ) ).asString() );
        currency.setSymbol( currencyJson.get( "symbol", "" ).asString() );
        currency.setIcon( currencyJson.get( "icon", "" ).asString() );

        if ( currency.type() == Domain::CurrencyTypeEnum::UNKNOWN ) {
            std::cerr << "ServerConfigurationFactory::createEconomy [INVALID CURRENCY TYPE] '" << currency.name() << "' (type must be CURRENCY_BASE or CURRENCY_PREMIUM)" << std::endl;
            continue;
        }

        if ( economy.currencyByType( currency.type() ) ) {
            std::cerr << "ServerConfigurationFactory::createEconomy [DUPLICATE CURRENCY TYPE] '" << currency.name() << "' ignored (only one currency per type, '" << economy.currencyByType( currency.type() )->name() << "' is already " << Domain::CurrencyHelper::typeToString( currency.type() ) << ")" << std::endl;
            continue;
        }

        economy.addCurrency( currency );
    }

    if ( !economy.currencyByType( Domain::CurrencyTypeEnum::BASE ) ) {
        std::cerr << "ServerConfigurationFactory::createEconomy [NO BASE CURRENCY] economy.currencies needs one entry with type CURRENCY_BASE; using a default" << std::endl;

        Domain::Currency fallback;
        fallback.setName( "Coin" );
        fallback.setIcon( "icon" );
        fallback.setType( Domain::CurrencyTypeEnum::BASE );
        economy.addFirstCurrency( fallback );
    }

    // --- Salon ---
    const Domain::HubCost editCost = Domain::HubCost::fromJson( economyJson[ "salon" ][ "editCost" ] );

    if ( editCost.isValid() && ( !editCost.isCurrency() || economy.currencyByType( editCost.currency() ) ) ) {
        economy.setAppearanceEditCost( editCost );

    } else {
        std::cerr << "ServerConfigurationFactory::createEconomy [APPEARANCE EDIT IS FREE] economy.salon.editCost needs a type (ITEM with an id, or a configured currency type) and an amount above 0" << std::endl;
    }

    // --- Merchant ---
    const int markupPercent = economyJson[ "merchant" ].get( "markupPercent", 0 ).asInt();

    if ( markupPercent < 0 ) {
        std::cerr << "ServerConfigurationFactory::createEconomy [INVALID MERCHANT MARKUP] economy.merchant.markupPercent can not be negative; using 0" << std::endl;

    } else {
        economy.setMerchantMarkupPercent( markupPercent );
    }

    // --- Treasury ---
    for ( const Json::Value& amountJson : economyJson[ "treasury" ][ "initial" ] ) {
        const Domain::HubCost amount = Domain::HubCost::fromJson( amountJson );

        if ( !amount.isValid() || !amount.isCurrency() || !economy.currencyByType( amount.currency() ) ) {
            std::cerr << "ServerConfigurationFactory::createEconomy [INVALID INITIAL TREASURY] economy.treasury.initial needs a configured currency type and an amount above 0" << std::endl;
            continue;
        }

        economy.addTreasuryInitial( amount );
    }

    return economy;
}

} // namespace Manager
