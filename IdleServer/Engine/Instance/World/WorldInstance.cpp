#include "WorldInstance.h"

#include <algorithm>
#include <exception>
#include <iostream>

#include <Domain/World/HotspotHelper.h>
#include <Engine/Manager/Appearance/AppearanceManager.h>
#include <Engine/Manager/Server/ServerConfigurationManager.h>
#include <Engine/Message/MessageReceiverType.h>
#include <Shared/Commons/Singleton.h>

namespace {

bool hasHotspot( const Domain::Hub& hub, const Domain::HotspotType type ) {
    return std::any_of( hub.hotspots().begin(), hub.hotspots().end(), [ type ]( const auto& hotspot ) {
        return hotspot->type() == type;
    } );
}

} // namespace

namespace Engine {

WorldInstance::WorldInstance( Domain::World* world ) :
    _mutex(),
    _commandMutex(),
    _world( world ),
    _commands(),
    _economyController( std::make_unique<HubEconomyController>( world ) ),
    _characters(),
    _stages(),
    _characterToStage() {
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

    _economyController->save();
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
    case Engine::MessageReceiverType::CHARACTER_BELT_SET:
    case Engine::MessageReceiverType::CHARACTER_BELT_USE:
    case Engine::MessageReceiverType::CHARACTER_SKILL_NODE_BUY:
        characterInstance->handleMessage( type, payload );
        break;

        // --- Hubs ---
    case Engine::MessageReceiverType::CHARACTER_APPEARANCE_SET:
        editAppearance( characterInstance, payload );
        break;

        // --- Merchants ---
    case Engine::MessageReceiverType::MERCHANT_OPEN:
        _economyController->openMerchant( characterInstance, payload );
        break;

    case Engine::MessageReceiverType::CHARACTER_ITEM_BUY:
        _economyController->buyItem( characterInstance, payload );
        break;

    case Engine::MessageReceiverType::CHARACTER_ITEM_SELL:
        _economyController->sellItem( characterInstance, payload );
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
    _economyController->depositCosts( idHub, hub->unlockCosts() );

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

    const auto& catalog = Commons::Singleton<Manager::AppearanceManager>::instance().catalog();
    const Domain::CharacterAppearance& current = character.appearance();

    Domain::CharacterAppearance appearance;
    bool changed = false;

    for ( const std::string& field : Domain::AppearanceCatalog::fields() ) {
        const std::string chosen = requested[ field ].asString();

        if ( !catalog.contains( field, chosen ) ) {
            return;
        }

        if ( chosen != current.value( field ) ) {
            if ( !catalog.isSalonField( field ) ) {
                return;
            }

            changed = true;
        }

        appearance.setValue( field, chosen );
    }

    if ( !changed ) {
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
    _economyController->depositCosts( hub->id(), costs );

    character.setAppearance( appearance );

    sendAppearance( characterInstance );
}

void WorldInstance::sendAppearance( CharacterInstance* characterInstance ) {
    Json::Value payload;
    payload[ "appearance" ] = characterInstance->character().appearance().toJson();
    payload[ "editCost" ] = Commons::Singleton<Manager::ServerConfigurationManager>::instance().economy().appearanceEditCost().toJson();

    characterInstance->sendMessage( MessageSenderType::CHARACTER_APPEARANCE, payload );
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

    if ( !currentHub->sceneLayers().empty() || currentHub->hasHero() ) {
        Json::Value sceneJson;

        Json::Value layersJson( Json::arrayValue );
        for ( const auto& layer : currentHub->sceneLayers() ) {
            layersJson.append( layer.toJson() );
        }
        sceneJson[ "layers" ] = layersJson;

        if ( currentHub->hasHero() ) {
            sceneJson[ "hero" ][ "x" ] = currentHub->heroX();
            sceneJson[ "hero" ][ "y" ] = currentHub->heroY();
        }

        hubJson[ "scene" ] = sceneJson;
    }

    hubJson[ "hotspots" ] = Json::Value( Json::arrayValue );

    for ( const auto& hotspot : currentHub->hotspots() ) {
        hubJson[ "hotspots" ].append( hotspot->toJson() );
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
        hubJson[ "completed" ] = isHubCompleted( character, *hub );
        hubJson[ "features" ] = featuresJson( *hub );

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
    payload[ "width" ] = _world->mapWidth();
    payload[ "height" ] = _world->mapHeight();
    payload[ "hubs" ] = hubsJson;
    payload[ "links" ] = linksJson;
    characterInstance->sendMessage( MessageSenderType::WORLD_MAP, payload );
}

Json::Value WorldInstance::featuresJson( const Domain::Hub& hub ) const {
    Json::Value features( Json::arrayValue );
    std::set<std::string> seen;

    for ( const auto& hotspot : hub.hotspots() ) {
        if ( hotspot->mapPresence() == Domain::MapPresenceEnum::NONE ) {
            continue;
        }

        const std::string type = Domain::HotspotHelper::typeToString( hotspot->type() );

        if ( seen.insert( type ).second ) {
            features.append( type );
        }
    }

    return features;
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

bool WorldInstance::isHubCompleted( Domain::Character& character, const Domain::Hub& hub ) const {
    const int lastLevel = hub.lastStageLevel();
    auto iterator = character.hubs().find( hub.id() );

    if ( lastLevel < 1 || iterator == character.hubs().end() ) {
        return false;
    }

    const Domain::CharacterStage& progress = iterator->second;

    return progress.stageLevel() > lastLevel || ( progress.stageLevel() == lastLevel && progress.completed() );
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
        _economyController->save();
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
