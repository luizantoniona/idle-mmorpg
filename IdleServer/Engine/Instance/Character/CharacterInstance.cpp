#include "CharacterInstance.h"

#include <iostream>

#include <Engine/Manager/Action/ActionManager.h>
#include <Engine/Manager/Item/ItemManager.h>
#include <Engine/Manager/Server/ServerConfigurationManager.h>
#include <Engine/Manager/Skill/SkillManager.h>
#include <Engine/Manager/Spell/SpellManager.h>
#include <Engine/Message/MessageSenderType.h>
#include <Repository/Character/CharacterRepository.h>
#include <Shared/Commons/Singleton.h>

namespace Engine {

CharacterInstance::CharacterInstance( std::unique_ptr<Domain::Character> character, Domain::World& world ) :
    _sessionId( "" ),
    _character( std::move( character ) ),
    _messageSender( _character->idCharacter() ),
    _controllers() {

    // --- Skills ---
    _skillsController = std::make_unique<CharacterSkillsController>( _eventBus, _messageSender, *_character, Commons::Singleton<Manager::SkillManager>::instance() );
    _controllers.push_back( _skillsController.get() );

    // --- Progression ---
    _progressionController = std::make_unique<CharacterProgressionController>( _eventBus, _messageSender, *_character, Commons::Singleton<Manager::ServerConfigurationManager>::instance().characters() );
    _controllers.push_back( _progressionController.get() );

    // --- Actions ---
    _actionsController = std::make_unique<CharacterActionsController>( _eventBus, _messageSender, *_character, world, Commons::Singleton<Manager::ActionManager>::instance(), Commons::Singleton<Manager::ItemManager>::instance(), Commons::Singleton<Manager::ServerConfigurationManager>::instance().server() );
    _controllers.push_back( _actionsController.get() );

    // --- Equipment --- Inventory --- Wallet ---
    _itemController = std::make_unique<CharacterItemController>( _eventBus, _messageSender, *_character, Commons::Singleton<Manager::ItemManager>::instance() );
    _controllers.push_back( _itemController.get() );

    // --- Belt ---
    _beltController = std::make_unique<CharacterBeltController>( _eventBus, _messageSender, *_character, Commons::Singleton<Manager::ItemManager>::instance(), Commons::Singleton<Manager::ServerConfigurationManager>::instance().characters(), Commons::Singleton<Manager::ServerConfigurationManager>::instance().server() );
    _controllers.push_back( _beltController.get() );

    // --- Spells ---
    _spellsController = std::make_unique<CharacterSpellsController>( _eventBus, _messageSender, *_character, Commons::Singleton<Manager::SpellManager>::instance() );
    _controllers.push_back( _spellsController.get() );

    // --- Vitals ---
    _vitalsController = std::make_unique<CharacterVitalsController>( _eventBus, _messageSender, *_character, Commons::Singleton<Manager::ServerConfigurationManager>::instance().server() );
    _controllers.push_back( _vitalsController.get() );

    // --- Combat ---
    _combatController = std::make_unique<CharacterCombatController>( _eventBus, _messageSender, *_character, Commons::Singleton<Manager::ServerConfigurationManager>::instance().server() );
    _controllers.push_back( _combatController.get() );

    // --- Effects ---
    _effectsController = std::make_unique<CharacterEffectsController>( _eventBus, _messageSender, *_character, Commons::Singleton<Manager::ItemManager>::instance(), Commons::Singleton<Manager::ServerConfigurationManager>::instance().server() );
    _controllers.push_back( _effectsController.get() );

    // --- Stage ---
    _stageController = std::make_unique<CharacterStageController>( _eventBus, _messageSender, *_character );
    _controllers.push_back( _stageController.get() );
}

std::string CharacterInstance::sessionId() const {
    return _sessionId;
}

void CharacterInstance::setSessionId( const std::string& sessionId ) {
    _sessionId = sessionId;
}

Domain::Character& CharacterInstance::character() {
    return *_character;
}

void CharacterInstance::onEnterWorld() {
    if ( !_character ) {
        return;
    }

    _messageSender.sendMessage( MessageSenderType::CHARACTER, _character->toJson() );

    for ( auto* controller : _controllers ) {
        controller->onEnterWorld();
    }
}

void CharacterInstance::onLeaveWorld() {
    if ( !_character ) {
        return;
    }

    for ( auto* controller : _controllers ) {
        controller->onLeaveWorld();
    }

    save();
}

bool CharacterInstance::save() {
    if ( !_character ) {
        return false;
    }

    const bool saved = Repository::CharacterRepository().updateCharacter( *_character );

    if ( !saved ) {
        std::cout << "CharacterInstance::save [FAILED] [CHARACTER] " << _character->idCharacter() << std::endl;
    }

    return saved;
}

void CharacterInstance::onTick() {
    if ( !_character ) {
        return;
    }

    for ( auto* controller : _controllers ) {
        controller->onTick();
    }
}

void CharacterInstance::handleMessage( MessageReceiverType type, const Json::Value& payload ) {
    switch ( type ) {
    case MessageReceiverType::CHARACTER_ACTION_SET:
        _actionsController->handleMessage( type, payload );
        break;
    case MessageReceiverType::CHARACTER_ITEM_EQUIP:
    case MessageReceiverType::CHARACTER_ITEM_USE:
        _itemController->handleMessage( type, payload );
        break;
    case MessageReceiverType::CHARACTER_BELT_SET:
    case MessageReceiverType::CHARACTER_BELT_USE:
        _beltController->handleMessage( type, payload );
        break;
    case MessageReceiverType::CHARACTER_SKILL_NODE_BUY:
        _skillsController->handleMessage( type, payload );
        break;
    case Engine::MessageReceiverType::CHARACTER_STAGE_NEXT:
        _stageController->handleMessage( type, payload );
        break;
    default:
        break;
    }
}

void CharacterInstance::sendMessage( MessageSenderType type, const Json::Value& payload ) {
    _messageSender.sendMessage( type, payload );
}

void CharacterInstance::publishEvent( CharacterEventType type, const Json::Value& payload ) {
    _eventBus.publish( CharacterEvent( type, payload ) );
}

bool CharacterInstance::canPay( const std::vector<Domain::HubCost>& costs ) {
    return _itemController->canPay( costs );
}

void CharacterInstance::pay( const std::vector<Domain::HubCost>& costs ) {
    _itemController->pay( costs );
}

} // namespace Engine
