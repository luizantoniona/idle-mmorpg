#include "WorldInstance.h"

#include <algorithm>
#include <exception>
#include <iostream>
#include <limits>

#include <Domain/Currency/CurrencyHelper.h>
#include <Domain/World/HotspotHelper.h>
#include <Engine/Manager/Appearance/AppearanceManager.h>
#include <Engine/Manager/Item/ItemManager.h>
#include <Engine/Manager/Server/ServerConfigurationManager.h>
#include <Engine/Message/MessageReceiverType.h>
#include <Repository/World/HubTreasuryRepository.h>
#include <Shared/Commons/Singleton.h>

namespace {

bool hasHotspot( const Domain::Hub& hub, const Domain::HotspotType type ) {
    for ( const auto& hotspot : hub.hotspots() ) {
        if ( hotspot.type() == type ) {
            return true;
        }
    }

    return false;
}

const Domain::HubHotspot* merchantById( const Domain::Hub& hub, const std::string& idHotspot ) {
    for ( const auto& hotspot : hub.hotspots() ) {
        if ( hotspot.type() == Domain::HotspotType::MERCHANT && hotspot.id() == idHotspot ) {
            return &hotspot;
        }
    }

    return nullptr;
}

} // namespace

namespace Engine {

WorldInstance::WorldInstance( Domain::World* world ) :
    _mutex(),
    _commandMutex(),
    _world( world ),
    _commands(),
    _treasuries( Repository::HubTreasuryRepository().findAll() ),
    _characters(),
    _stages(),
    _characterToStage() {
    seedTreasuries();
}

void WorldInstance::enqueueCommand( std::unique_ptr<WorldCommand> command ) {
    if ( !command ) {
        return;
    }

    std::lock_guard<std::mutex> lock( _commandMutex );
    _commands.push_back( std::move( command ) );
}

bool WorldInstance::addCharacter( const std::string& sessionId, std::unique_ptr<CharacterInstance> characterInstance ) {
    if ( !characterInstance ) {
        return false;
    }

    characterInstance->setSessionId( sessionId );

    Domain::Character& character = characterInstance->character();

    Domain::Hub* hub = _world->hubById( character.idHub() );

    if ( !hub ) {
        hub = _world->startingHub();

        if ( !hub ) {
            return false;
        }

        character.setIdHub( hub->id() );
    }

    Domain::CharacterStage& characterStage = character.stage();

    if ( !hub->hasUnlock() ) {
        characterStage.setUnlocked( true );
    }

    Domain::Stage* stage = hub->stageByLevel( characterStage.stageLevel() );

    if ( !stage ) {
        if ( hub->stages().empty() ) {
            return false;
        }

        stage = hub->stages().front().get();
        characterStage.setStageLevel( stage->level() );
    }

    std::lock_guard lock( _mutex );

    if ( hasCharacterLocked( sessionId, character.idCharacter() ) ) {
        std::cout << "WorldInstance::addCharacter [REJECTED] already in world [CHARACTER] " << character.idCharacter() << " [SESSION] " << sessionId << std::endl;
        return false;
    }

    auto& stageInstance = _stages[ std::make_pair( hub->id(), stage->level() ) ];
    if ( !stageInstance ) {
        stageInstance = std::make_unique<StageInstance>( stage );
    }

    if ( stageInstance->addCharacter( sessionId, characterInstance.get() ) ) {
        _characters[ sessionId ] = std::move( characterInstance );
        _characterToStage[ sessionId ] = stageInstance.get();

        _characters[ sessionId ]->onEnterWorld();

        sendHubMessages( _characters[ sessionId ].get() );
        sendAppearance( _characters[ sessionId ].get() );

        return true;
    }

    return false;
}

void WorldInstance::removeCharacter( const std::string& sessionId, const int idCharacter ) {
    std::lock_guard lock( _mutex );

    auto ownerIterator = _characters.find( sessionId );

    if ( ownerIterator == _characters.end() || ownerIterator->second->character().idCharacter() != idCharacter ) {
        return;
    }

    auto stageIterator = _characterToStage.find( sessionId );

    if ( stageIterator != _characterToStage.end() ) {
        StageInstance* stageInstance = stageIterator->second;

        if ( stageInstance ) {
            stageInstance->removeCharacter( sessionId );
        }

        _characterToStage.erase( stageIterator );
    }

    auto characterIterator = _characters.find( sessionId );

    if ( characterIterator != _characters.end() ) {

        characterIterator->second->onLeaveWorld();

        _characters.erase( characterIterator );
    }
}

bool WorldInstance::moveCharacter( const std::string& sessionId, CharacterInstance* characterInstance, StageInstance* currentStageInstance, Domain::Stage* nextStage ) {
    std::lock_guard lock( _mutex );

    if ( currentStageInstance ) {
        currentStageInstance->removeCharacter( sessionId );
    }

    auto& nextStageInstance = _stages[ std::make_pair( characterInstance->character().idHub(), nextStage->level() ) ];
    if ( !nextStageInstance ) {
        nextStageInstance = std::make_unique<StageInstance>( nextStage );
    }

    if ( nextStageInstance->addCharacter( sessionId, characterInstance ) ) {
        _characterToStage[ sessionId ] = nextStageInstance.get();
        return true;
    }

    if ( currentStageInstance ) {
        currentStageInstance->addCharacter( sessionId, characterInstance );
        _characterToStage[ sessionId ] = currentStageInstance;
    }

    return false;
}

StageInstance* WorldInstance::characterStageInstance( const std::string& sessionId ) {
    std::lock_guard lock( _mutex );
    auto it = _characterToStage.find( sessionId );
    if ( it != _characterToStage.end() ) {
        return it->second;
    }
    return nullptr;
}

void WorldInstance::tick() {
    processCommands();

    std::lock_guard lock( _mutex );
    for ( auto& [ _, stage ] : _stages ) {
        stage->tick();
    }
}

void WorldInstance::saveAll() {
    std::lock_guard lock( _mutex );

    int saved = 0;

    for ( auto& [ sessionId, characterInstance ] : _characters ) {
        if ( characterInstance->save() ) {
            ++saved;
        }
    }

    std::cout << "WorldInstance::saveAll [SAVED] " << saved << " / " << _characters.size() << std::endl;

    saveTreasuries();
}

void WorldInstance::handleMessage( const std::string& sessionId, const MessageReceiverType type, const Json::Value& payload ) {
    CharacterInstance* characterInstance = nullptr;
    StageInstance* stageInstance = nullptr;

    {
        std::lock_guard<std::mutex> lock( _mutex );

        auto itChar = _characters.find( sessionId );
        if ( itChar != _characters.end() ) {
            characterInstance = itChar->second.get();
        }

        auto itStage = _characterToStage.find( sessionId );
        if ( itStage != _characterToStage.end() ) {
            stageInstance = itStage->second;
        }
    }

    if ( !characterInstance || !stageInstance ) {
        return;
    }

    switch ( type ) {

        // --- Stage ---
    case Engine::MessageReceiverType::COMBAT_ROOM_CREATE:
    case Engine::MessageReceiverType::COMBAT_ROOM_ENTER:
    case Engine::MessageReceiverType::COMBAT_ROOM_EXIT:
    case Engine::MessageReceiverType::COMBAT_ROOM_READY:
    case Engine::MessageReceiverType::COMBAT_ROOM_AUTO:
    case Engine::MessageReceiverType::CHARACTER_CAST_SPELL:
        stageInstance->handleMessage( characterInstance, type, payload );
        break;

        // --- Character ---
    case Engine::MessageReceiverType::CHARACTER_ACTION_SET:
    case Engine::MessageReceiverType::CHARACTER_ITEM_EQUIP:
    case Engine::MessageReceiverType::CHARACTER_ITEM_USE:
    case Engine::MessageReceiverType::CHARACTER_SKILL_NODE_BUY:
        characterInstance->handleMessage( type, payload );
        break;

        // --- Hubs ---
    case Engine::MessageReceiverType::CHARACTER_APPEARANCE_SET:
        editAppearance( characterInstance, payload );
        break;

    case Engine::MessageReceiverType::CHARACTER_ITEM_BUY:
        buyItem( characterInstance, payload );
        break;

    case Engine::MessageReceiverType::CHARACTER_HUB_UNLOCK:
        unlockHub( characterInstance, payload[ "hub" ].asString() );
        break;

    case Engine::MessageReceiverType::CHARACTER_HUB_TRAVEL:
        travelToHub( sessionId, characterInstance, stageInstance, payload[ "hub" ].asString() );
        break;

    case Engine::MessageReceiverType::WORLD_MAP_GET:
        sendWorldMap( characterInstance );
        break;

        // --- Character and Stage ---
    case Engine::MessageReceiverType::CHARACTER_STAGE_NEXT: {
        if ( !characterInstance->character().stage().completed() ) {
            return;
        }

        const int nextStageLevel = characterInstance->character().stage().stageLevel() + 1;
        Domain::Hub* hub = _world->hubById( characterInstance->character().idHub() );
        Domain::Stage* nextStage = hub ? hub->stageByLevel( nextStageLevel ) : nullptr;
        if ( !nextStage ) {
            return;
        }

        stageInstance->handleMessage( characterInstance, type, payload );

        characterInstance->handleMessage( type, payload );

        moveCharacter( sessionId, characterInstance, stageInstance, nextStage );

        characterInstance->sendMessage( MessageSenderType::CHARACTER_STAGE, characterInstance->character().stage().toJson() );

        break;
    }

    default:
        break;
    }
}

void WorldInstance::unlockHub( CharacterInstance* characterInstance, const std::string& idHub ) {
    Domain::Character& character = characterInstance->character();

    Domain::Hub* hub = _world->hubById( idHub );

    if ( !hub || !hub->hasUnlock() || !_world->connected( character.idHub(), idHub ) ) {
        return;
    }

    if ( isHubUnlocked( character, *hub ) ) {
        return;
    }

    if ( character.progression().level() < hub->unlockMinLevel() || !areRequirementsMet( character, *hub ) ) {
        return;
    }

    if ( !characterInstance->canPay( hub->unlockCosts() ) ) {
        return;
    }

    characterInstance->pay( hub->unlockCosts() );
    depositInTreasury( idHub, hub->unlockCosts() );

    Domain::CharacterStage& hubProgress = character.hubs()[ idHub ];
    hubProgress.setIdHub( idHub );
    hubProgress.setUnlocked( true );

    if ( hubProgress.stageLevel() < 1 ) {
        hubProgress.setStageLevel( 1 );
    }

    sendHubMessages( characterInstance );
}

void WorldInstance::travelToHub( const std::string& sessionId, CharacterInstance* characterInstance, StageInstance* currentStageInstance, const std::string& idHub ) {
    Domain::Character& character = characterInstance->character();

    if ( idHub == character.idHub() ) {
        return;
    }

    Domain::Hub* hub = _world->hubById( idHub );

    if ( !hub || !_world->connected( character.idHub(), idHub ) || !isHubUnlocked( character, *hub ) ) {
        return;
    }

    Domain::CharacterStage& hubProgress = character.hubs()[ idHub ];
    hubProgress.setIdHub( idHub );
    hubProgress.setUnlocked( true );

    if ( hubProgress.stageLevel() < 1 ) {
        hubProgress.setStageLevel( 1 );
    }

    Domain::Stage* stage = hub->stageByLevel( hubProgress.stageLevel() );

    if ( !stage ) {
        if ( hub->stages().empty() ) {
            return;
        }

        stage = hub->stages().front().get();
        hubProgress.setStageLevel( stage->level() );
    }

    const std::string previousIdHub = character.idHub();
    character.setIdHub( idHub );

    if ( !moveCharacter( sessionId, characterInstance, currentStageInstance, stage ) ) {
        character.setIdHub( previousIdHub );
        return;
    }

    characterInstance->publishEvent( CharacterEventType::STAGE_LEVEL_CHANGED, Json::Value() );
    characterInstance->sendMessage( MessageSenderType::CHARACTER_STAGE, character.stage().toJson() );

    sendHubMessages( characterInstance );
}

void WorldInstance::editAppearance( CharacterInstance* characterInstance, const Json::Value& payload ) {
    Domain::Character& character = characterInstance->character();

    Domain::Hub* hub = _world->hubById( character.idHub() );

    if ( !hub || !hasHotspot( *hub, Domain::HotspotType::SALON ) ) {
        return;
    }

    const Json::Value& requested = payload[ "appearance" ];

    Domain::CharacterAppearance appearance;
    appearance.setBody( requested[ "body" ].asString() );
    appearance.setSkinTone( requested[ "skinTone" ].asString() );
    appearance.setHair( requested[ "hair" ].asString() );
    appearance.setHairColor( requested[ "hairColor" ].asString() );

    const auto& catalog = Commons::Singleton<Manager::AppearanceManager>::instance().catalog();

    if ( !catalog.contains( Domain::AppearanceCatalog::FIELD_BODY, appearance.body() ) || !catalog.contains( Domain::AppearanceCatalog::FIELD_SKIN_TONE, appearance.skinTone() ) || !catalog.contains( Domain::AppearanceCatalog::FIELD_HAIR, appearance.hair() ) || !catalog.contains( Domain::AppearanceCatalog::FIELD_HAIR_COLOR, appearance.hairColor() ) ) {
        return;
    }

    const Domain::CharacterAppearance& current = character.appearance();

    if ( appearance.body() == current.body() && appearance.skinTone() == current.skinTone() && appearance.hair() == current.hair() && appearance.hairColor() == current.hairColor() ) {
        return;
    }

    const Domain::HubCost& editCost = Commons::Singleton<Manager::ServerConfigurationManager>::instance().economy().appearanceEditCost();

    std::vector<Domain::HubCost> costs;

    if ( editCost.isValid() ) {
        costs.push_back( editCost );
    }

    if ( !characterInstance->canPay( costs ) ) {
        return;
    }

    characterInstance->pay( costs );
    depositInTreasury( hub->id(), costs );

    character.setAppearance( appearance );

    sendAppearance( characterInstance );
}

void WorldInstance::sendAppearance( CharacterInstance* characterInstance ) {
    Json::Value payload;
    payload[ "appearance" ] = characterInstance->character().appearance().toJson();
    payload[ "editCost" ] = Commons::Singleton<Manager::ServerConfigurationManager>::instance().economy().appearanceEditCost().toJson();

    characterInstance->sendMessage( MessageSenderType::CHARACTER_APPEARANCE, payload );
}

void WorldInstance::buyItem( CharacterInstance* characterInstance, const Json::Value& payload ) {
    const Domain::Hub* hub = _world->hubById( characterInstance->character().idHub() );

    if ( !hub ) {
        return;
    }

    const std::string idItem = payload[ "item" ].asString();
    const int amount = payload[ "amount" ].asInt();
    const Domain::HubHotspot* merchant = merchantById( *hub, payload[ "hotspot" ].asString() );

    if ( !merchant || amount < 1 || !merchant->sells( idItem ) ) {
        return;
    }

    const Domain::Item* item = Commons::Singleton<Manager::ItemManager>::instance().itemById( idItem );

    if ( !item ) {
        return;
    }

    const long long total = static_cast<long long>( merchantPrice( *item ) ) * amount;

    if ( total > ( std::numeric_limits<int>::max )() ) {
        return;
    }

    Domain::HubCost cost;
    cost.setCurrency( Domain::CurrencyTypeEnum::BASE );
    cost.setAmount( static_cast<int>( total ) );

    const std::vector<Domain::HubCost> costs = { cost };

    if ( !characterInstance->canPay( costs ) ) {
        return;
    }

    characterInstance->pay( costs );
    depositInTreasury( hub->id(), costs );

    Json::Value gained;
    gained[ "item" ] = idItem;
    gained[ "amount" ] = amount;
    characterInstance->publishEvent( CharacterEventType::ITEM_GAINED, gained );
}

int WorldInstance::merchantPrice( const Domain::Item& item ) const {
    const long long markedUp = static_cast<long long>( item.price() ) * ( 100 + Commons::Singleton<Manager::ServerConfigurationManager>::instance().economy().merchantMarkupPercent() );
    const long long rounded = ( markedUp + 99 ) / 100;

    return static_cast<int>( ( std::min )( rounded, static_cast<long long>( ( std::numeric_limits<int>::max )() ) ) );
}

Json::Value WorldInstance::merchantStockJson( const Domain::HubHotspot& merchant ) const {
    Json::Value stockJson( Json::arrayValue );
    const auto& itemManager = Commons::Singleton<Manager::ItemManager>::instance();

    for ( const std::string& idItem : merchant.stock() ) {
        const Domain::Item* item = itemManager.itemById( idItem );

        if ( !item ) {
            continue;
        }

        Domain::HubCost cost;
        cost.setCurrency( Domain::CurrencyTypeEnum::BASE );
        cost.setAmount( merchantPrice( *item ) );

        Json::Value entryJson;
        entryJson[ "item" ] = item->toJson();
        entryJson[ "cost" ] = cost.toJson();
        stockJson.append( entryJson );
    }

    return stockJson;
}

void WorldInstance::depositInTreasury( const std::string& idHub, const std::vector<Domain::HubCost>& costs ) {
    for ( const auto& cost : costs ) {
        if ( cost.isCurrency() && cost.amount() > 0 ) {
            _treasuries[ idHub ].deposit( Domain::CurrencyHelper::typeToString( cost.currency() ), cost.amount() );
        }
    }
}

void WorldInstance::seedTreasuries() {
    const auto& initial = Commons::Singleton<Manager::ServerConfigurationManager>::instance().economy().treasuryInitial();

    if ( initial.empty() || !_world ) {
        return;
    }

    for ( const auto& hub : _world->hubs() ) {
        if ( !hasHotspot( *hub, Domain::HotspotType::MERCHANT ) ) {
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

    saveTreasuries();
}

void WorldInstance::saveTreasuries() {
    for ( auto& [ idHub, treasury ] : _treasuries ) {
        if ( !treasury.changed() ) {
            continue;
        }

        if ( Repository::HubTreasuryRepository().updateTreasury( idHub, treasury ) ) {
            treasury.markSaved();

        } else {
            std::cerr << "WorldInstance::saveTreasuries [SQL ERROR] treasury of hub " << idHub << " was NOT saved" << std::endl;
        }
    }
}

void WorldInstance::sendHubMessages( CharacterInstance* characterInstance ) {
    Domain::Character& character = characterInstance->character();

    Domain::Hub* currentHub = _world->hubById( character.idHub() );

    if ( !currentHub ) {
        return;
    }

    Json::Value hubJson;
    hubJson[ "id" ] = currentHub->id();
    hubJson[ "name" ] = currentHub->name();
    hubJson[ "description" ] = currentHub->description();

    if ( !currentHub->background().empty() || currentHub->hasHero() ) {
        Json::Value sceneJson;

        if ( !currentHub->background().empty() ) {
            sceneJson[ "background" ] = currentHub->background();
        }

        if ( currentHub->hasHero() ) {
            sceneJson[ "hero" ][ "x" ] = currentHub->heroX();
            sceneJson[ "hero" ][ "y" ] = currentHub->heroY();
        }

        hubJson[ "scene" ] = sceneJson;
    }

    hubJson[ "hotspots" ] = Json::Value( Json::arrayValue );

    for ( const auto& hotspot : currentHub->hotspots() ) {
        Json::Value hotspotJson = hotspot.toJson();

        if ( hotspot.type() == Domain::HotspotType::MERCHANT ) {
            hotspotJson[ "stock" ] = merchantStockJson( hotspot );
        }

        hubJson[ "hotspots" ].append( hotspotJson );
    }

    Json::Value hubPayload;
    hubPayload[ "hub" ] = hubJson;
    characterInstance->sendMessage( MessageSenderType::HUB, hubPayload );

    sendWorldMap( characterInstance );
}

void WorldInstance::sendWorldMap( CharacterInstance* characterInstance ) {
    Domain::Character& character = characterInstance->character();

    Json::Value hubsJson( Json::arrayValue );
    Json::Value linksJson( Json::arrayValue );
    std::set<std::string> discovered;

    for ( const auto& hub : _world->hubs() ) {
        if ( isHubDiscovered( character, *hub ) ) {
            discovered.insert( hub->id() );
        }
    }

    for ( const auto& hub : _world->hubs() ) {
        if ( discovered.find( hub->id() ) == discovered.end() ) {
            continue;
        }

        const bool unlocked = isHubUnlocked( character, *hub );

        Json::Value hubJson;
        hubJson[ "id" ] = hub->id();
        hubJson[ "name" ] = hub->name();
        hubJson[ "description" ] = hub->description();
        hubJson[ "x" ] = hub->mapX();
        hubJson[ "y" ] = hub->mapY();
        hubJson[ "current" ] = hub->id() == character.idHub();
        hubJson[ "adjacent" ] = _world->connected( character.idHub(), hub->id() );
        hubJson[ "unlocked" ] = unlocked;
        hubJson[ "activities" ] = activitiesJson( *hub );

        if ( !unlocked ) {
            hubJson[ "unlock" ] = unlockJson( character, *hub );
        }

        hubsJson.append( hubJson );

        for ( const std::string& neighborId : _world->neighbors( hub->id() ) ) {
            if ( hub->id() < neighborId && discovered.find( neighborId ) != discovered.end() ) {
                Json::Value linkJson;
                linkJson[ "from" ] = hub->id();
                linkJson[ "to" ] = neighborId;
                linksJson.append( linkJson );
            }
        }
    }

    Json::Value payload;
    payload[ "hubs" ] = hubsJson;
    payload[ "links" ] = linksJson;
    characterInstance->sendMessage( MessageSenderType::WORLD_MAP, payload );
}

Json::Value WorldInstance::activitiesJson( const Domain::Hub& hub ) const {
    Json::Value activities( Json::arrayValue );
    std::set<std::string> seen;

    for ( const auto& hotspot : hub.hotspots() ) {
        if ( !Domain::HotspotHelper::isActivity( hotspot.type() ) ) {
            continue;
        }

        const std::string type = Domain::HotspotHelper::typeToString( hotspot.type() );

        if ( seen.insert( type ).second ) {
            activities.append( type );
        }
    }

    return activities;
}

Json::Value WorldInstance::unlockJson( Domain::Character& character, const Domain::Hub& hub ) const {
    Json::Value costsJson( Json::arrayValue );

    for ( const auto& cost : hub.unlockCosts() ) {
        costsJson.append( cost.toJson() );
    }

    Json::Value requiresJson( Json::arrayValue );

    for ( const auto& requirement : hub.unlockRequirements() ) {
        const Domain::Hub* required = _world->hubById( requirement.idHub() );

        Json::Value requirementJson;
        requirementJson[ "hub" ] = requirement.idHub();
        requirementJson[ "hubName" ] = required ? required->name() : requirement.idHub();
        requirementJson[ "stage" ] = requirement.stage();
        requirementJson[ "met" ] = isRequirementMet( character, requirement );
        requiresJson.append( requirementJson );
    }

    Json::Value json;
    json[ "minLevel" ] = hub.unlockMinLevel();
    json[ "cost" ] = costsJson;
    json[ "requires" ] = requiresJson;

    return json;
}

bool WorldInstance::isRequirementMet( Domain::Character& character, const Domain::HubRequirement& requirement ) const {
    auto iterator = character.hubs().find( requirement.idHub() );

    if ( iterator == character.hubs().end() ) {
        return false;
    }

    const Domain::CharacterStage& progress = iterator->second;

    return progress.stageLevel() > requirement.stage() || ( progress.stageLevel() == requirement.stage() && progress.completed() );
}

bool WorldInstance::areRequirementsMet( Domain::Character& character, const Domain::Hub& hub ) const {
    for ( const auto& requirement : hub.unlockRequirements() ) {
        if ( !isRequirementMet( character, requirement ) ) {
            return false;
        }
    }

    return true;
}

bool WorldInstance::isHubDiscovered( Domain::Character& character, const Domain::Hub& hub ) const {
    if ( isHubUnlocked( character, hub ) ) {
        return true;
    }

    for ( const std::string& neighborId : _world->neighbors( hub.id() ) ) {
        const Domain::Hub* neighbor = _world->hubById( neighborId );

        if ( neighbor && isHubUnlocked( character, *neighbor ) ) {
            return true;
        }
    }

    return false;
}

bool WorldInstance::isHubUnlocked( Domain::Character& character, const Domain::Hub& hub ) const {
    if ( !hub.hasUnlock() ) {
        return true;
    }

    auto iterator = character.hubs().find( hub.id() );

    return iterator != character.hubs().end() && iterator->second.unlocked();
}

void WorldInstance::processCommands() {
    std::vector<std::unique_ptr<WorldCommand>> commands;

    {
        std::lock_guard<std::mutex> lock( _commandMutex );
        commands.swap( _commands );
    }

    for ( auto& command : commands ) {
        try {
            command->execute( *this );

        } catch ( const std::exception& exception ) {
            std::cerr << "WorldInstance::processCommands [FAILED] " << exception.what() << std::endl;
        }
    }

    if ( !commands.empty() ) {
        saveTreasuries();
    }
}

bool WorldInstance::hasCharacterLocked( const std::string& sessionId, const int idCharacter ) const {
    if ( _characters.find( sessionId ) != _characters.end() ) {
        return true;
    }

    for ( const auto& [ otherSessionId, characterInstance ] : _characters ) {
        if ( characterInstance && characterInstance->character().idCharacter() == idCharacter ) {
            return true;
        }
    }

    return false;
}

} // namespace Engine
