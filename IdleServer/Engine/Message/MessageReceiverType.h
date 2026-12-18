#ifndef MESSAGERECEIVERTYPE_H
#define MESSAGERECEIVERTYPE_H

namespace Engine {

enum class MessageReceiverType {
    UNKNOWN,

    // --- Character Updates ---
    CHARACTER_ACTION_SET,
    CHARACTER_ITEM_EQUIP,
    CHARACTER_ITEM_USE,
    CHARACTER_CAST_SPELL,
    CHARACTER_SKILL_NODE_BUY,

    CHARACTER_STAGE_NEXT,

    // --- Hubs ---
    CHARACTER_HUB_UNLOCK,
    CHARACTER_HUB_TRAVEL,
    WORLD_MAP_GET,

    // --- Combat Rooms Updates ---
    COMBAT_ROOM_CREATE,
    COMBAT_ROOM_ENTER,
    COMBAT_ROOM_EXIT,
    COMBAT_ROOM_READY,
    COMBAT_ROOM_AUTO,
};

} // namespace Engine

#endif // MESSAGERECEIVERTYPE_H
