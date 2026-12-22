#include "MessageReceiver.h"

#include <iostream>

#include <Domain/Appearance/AppearanceCatalog.h>
#include <Engine/Message/MessageHelper.h>
#include <Engine/Message/MessageReceiverType.h>
#include <Shared/Commons/Singleton.h>
#include <Shared/Helper/JsonHelper.h>

namespace {

constexpr std::size_t MAX_MESSAGE_SIZE = 4096;

bool hasInt( const Json::Value& payload, const char* key ) {
    return payload.isMember( key ) && payload[ key ].isInt();
}

bool hasBool( const Json::Value& payload, const char* key ) {
    return payload.isMember( key ) && payload[ key ].isBool();
}

bool hasString( const Json::Value& payload, const char* key ) {
    return payload.isMember( key ) && payload[ key ].isString();
}

bool hasAppearance( const Json::Value& payload ) {
    if ( !payload.isMember( "appearance" ) || !payload[ "appearance" ].isObject() ) {
        return false;
    }

    const Json::Value& appearance = payload[ "appearance" ];

    for ( const std::string& field : Domain::AppearanceCatalog::fields() ) {
        if ( !hasString( appearance, field.c_str() ) ) {
            return false;
        }
    }

    return true;
}

bool isPayloadValid( const Engine::MessageReceiverType type, const Json::Value& payload ) {
    switch ( type ) {
    case Engine::MessageReceiverType::CHARACTER_ACTION_SET:
        return hasInt( payload, "type" ) && hasString( payload, "option" );

    case Engine::MessageReceiverType::CHARACTER_ITEM_EQUIP:
        return hasString( payload, "item" ) && hasString( payload, "slot" );

    case Engine::MessageReceiverType::CHARACTER_ITEM_USE:
        return hasString( payload, "item" );

    case Engine::MessageReceiverType::CHARACTER_BELT_SET:
        return hasInt( payload, "slot" ) && hasString( payload, "item" );

    case Engine::MessageReceiverType::CHARACTER_BELT_USE:
        return hasInt( payload, "slot" );

    case Engine::MessageReceiverType::CHARACTER_ITEM_BUY:
    case Engine::MessageReceiverType::CHARACTER_ITEM_SELL:
        return hasString( payload, "hotspot" ) && hasString( payload, "item" ) && hasInt( payload, "amount" );

    case Engine::MessageReceiverType::MERCHANT_OPEN:
        return hasString( payload, "hotspot" );

    case Engine::MessageReceiverType::CHARACTER_CAST_SPELL:
        return hasString( payload, "id" );

    case Engine::MessageReceiverType::CHARACTER_SKILL_NODE_BUY:
        return hasString( payload, "skill" ) && hasString( payload, "node" );

    case Engine::MessageReceiverType::CHARACTER_APPEARANCE_SET:
        return hasAppearance( payload );

    case Engine::MessageReceiverType::COMBAT_ROOM_ENTER:
        return hasString( payload, "roomId" );

    case Engine::MessageReceiverType::COMBAT_ROOM_READY:
        return hasBool( payload, "ready" );

    case Engine::MessageReceiverType::COMBAT_ROOM_AUTO:
        return hasBool( payload, "enabled" );

    case Engine::MessageReceiverType::CHARACTER_HUB_UNLOCK:
    case Engine::MessageReceiverType::CHARACTER_HUB_TRAVEL:
        return hasString( payload, "hub" );

    case Engine::MessageReceiverType::CHARACTER_STAGE_NEXT:
    case Engine::MessageReceiverType::WORLD_MAP_GET:
    case Engine::MessageReceiverType::COMBAT_ROOM_CREATE:
    case Engine::MessageReceiverType::COMBAT_ROOM_EXIT:
        return true;

    default:
        return false;
    }
}

} // namespace

namespace Network {

MessageReceiver::MessageReceiver() {
    _worldManager = &Commons::Singleton<Manager::WorldManager>::instance();
}

void MessageReceiver::receive( const std::string& sessionId, const std::string& message ) {
    if ( message.empty() ) {
        return;
    }

    if ( message.size() > MAX_MESSAGE_SIZE ) {
        std::cout << "MessageReceiver::receive [REJECTED] message too large from session " << sessionId << std::endl;
        return;
    }

    Json::Value messageJson = Helper::JsonHelper::parseJsonString( message );

    if ( messageJson.isNull() || !messageJson.isObject() ) {
        std::cout << "MessageReceiver::receive [REJECTED] malformed json from session " << sessionId << std::endl;
        return;
    }

    if ( !messageJson[ "type" ].isString() ) {
        std::cout << "MessageReceiver::receive [REJECTED] invalid type from session " << sessionId << std::endl;
        return;
    }

    const Engine::MessageReceiverType type = Engine::MessageHelper::stringToType( messageJson[ "type" ].asString() );

    if ( type == Engine::MessageReceiverType::UNKNOWN ) {
        std::cout << "MessageReceiver::receive [REJECTED] unknown type from session " << sessionId << std::endl;
        return;
    }

    Json::Value payload = messageJson.isMember( "payload" ) ? messageJson[ "payload" ] : Json::Value( Json::objectValue );

    if ( payload.isNull() ) {
        payload = Json::Value( Json::objectValue );
    }

    if ( !payload.isObject() || !isPayloadValid( type, payload ) ) {
        std::cout << "MessageReceiver::receive [REJECTED] invalid payload from session " << sessionId << std::endl;
        return;
    }

    _worldManager->handleMessage( sessionId, type, payload );
}

} // namespace Network
