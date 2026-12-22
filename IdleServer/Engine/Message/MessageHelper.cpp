#include "MessageHelper.h"

#include <unordered_map>

namespace Engine {

MessageReceiverType MessageHelper::stringToType( const std::string& type ) {
    static const std::unordered_map<std::string, MessageReceiverType> map = {
        { "CHARACTER_ACTION_SET", MessageReceiverType::CHARACTER_ACTION_SET },
        { "CHARACTER_ITEM_EQUIP", MessageReceiverType::CHARACTER_ITEM_EQUIP },
        { "CHARACTER_ITEM_USE", MessageReceiverType::CHARACTER_ITEM_USE },
        { "CHARACTER_ITEM_BUY", MessageReceiverType::CHARACTER_ITEM_BUY },
        { "CHARACTER_ITEM_SELL", MessageReceiverType::CHARACTER_ITEM_SELL },
        { "CHARACTER_BELT_SET", MessageReceiverType::CHARACTER_BELT_SET },
        { "CHARACTER_BELT_USE", MessageReceiverType::CHARACTER_BELT_USE },
        { "CHARACTER_CAST_SPELL", MessageReceiverType::CHARACTER_CAST_SPELL },
        { "CHARACTER_SKILL_NODE_BUY", MessageReceiverType::CHARACTER_SKILL_NODE_BUY },
        { "CHARACTER_APPEARANCE_SET", MessageReceiverType::CHARACTER_APPEARANCE_SET },

        { "CHARACTER_STAGE_NEXT", MessageReceiverType::CHARACTER_STAGE_NEXT },

        { "CHARACTER_HUB_UNLOCK", MessageReceiverType::CHARACTER_HUB_UNLOCK },
        { "CHARACTER_HUB_TRAVEL", MessageReceiverType::CHARACTER_HUB_TRAVEL },
        { "WORLD_MAP_GET", MessageReceiverType::WORLD_MAP_GET },

        { "MERCHANT_OPEN", MessageReceiverType::MERCHANT_OPEN },

        { "COMBAT_ROOM_CREATE", MessageReceiverType::COMBAT_ROOM_CREATE },
        { "COMBAT_ROOM_ENTER", MessageReceiverType::COMBAT_ROOM_ENTER },
        { "COMBAT_ROOM_EXIT", MessageReceiverType::COMBAT_ROOM_EXIT },
        { "COMBAT_ROOM_READY", MessageReceiverType::COMBAT_ROOM_READY },
        { "COMBAT_ROOM_AUTO", MessageReceiverType::COMBAT_ROOM_AUTO },
    };

    auto it = map.find( type );
    return it != map.end() ? it->second : MessageReceiverType::UNKNOWN;
}

std::string MessageHelper::typeToString( const MessageSenderType type ) {
    switch ( type ) {

    // --- Character Updates ---
    case MessageSenderType::CHARACTER:
        return "CHARACTER";
    case MessageSenderType::CHARACTER_ACTIONS:
        return "CHARACTER_ACTIONS";
    case MessageSenderType::CHARACTER_APPEARANCE:
        return "CHARACTER_APPEARANCE";
    case MessageSenderType::CHARACTER_BELT:
        return "CHARACTER_BELT";
    case MessageSenderType::CHARACTER_COMBAT:
        return "CHARACTER_COMBAT";
    case MessageSenderType::CHARACTER_EFFECTS:
        return "CHARACTER_EFFECTS";
    case MessageSenderType::CHARACTER_EQUIPMENT:
        return "CHARACTER_EQUIPMENT";
    case MessageSenderType::CHARACTER_INVENTORY:
        return "CHARACTER_INVENTORY";
    case MessageSenderType::CHARACTER_PROGRESSION:
        return "CHARACTER_PROGRESSION";
    case MessageSenderType::CHARACTER_SKILLS:
        return "CHARACTER_SKILLS";
    case MessageSenderType::CHARACTER_SKILL_TREES:
        return "CHARACTER_SKILL_TREES";
    case MessageSenderType::CHARACTER_SPELLS:
        return "CHARACTER_SPELLS";
    case MessageSenderType::CHARACTER_STAGE:
        return "CHARACTER_STAGE";
    case MessageSenderType::CHARACTER_VITALS:
        return "CHARACTER_VITALS";
    case MessageSenderType::CHARACTER_WALLET:
        return "CHARACTER_WALLET";

    // --- Stage Updates ---
    case MessageSenderType::STAGE:
        return "STAGE";

    // --- Hub Updates ---
    case MessageSenderType::HUB:
        return "HUB";
    case MessageSenderType::WORLD_MAP:
        return "WORLD_MAP";
    case MessageSenderType::MERCHANT:
        return "MERCHANT";

    // --- Combat Rooms Updates ---
    case MessageSenderType::COMBAT_ROOMS:
        return "COMBAT_ROOMS";

    // --- Combat Updates ---
    case MessageSenderType::COMBAT:
        return "COMBAT";

    default:
        return "UNKNOWN";
    }
}

} // namespace Engine
