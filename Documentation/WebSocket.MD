# 📘 WebSocket Documentation

### Overview

The WebSocket endpoint (`/ws/character`) is the primary channel for real‑time, bidirectional traffic between client and server. Before opening a socket the client should have a valid session ID obtained via the HTTP API; the token is passed either as an `Authorization: X-Session <id>` header or as the `sid` query parameter. Once the connection is established, every message must follow the JSON envelope described below.

This document lists the supported event types along with general payload guidelines.

All payloads are **JSON-encoded**, and each message is categorized by a type (event name) that defines its purpose.

### Key Features:
- Real-time updates for character stats, inventory, equipment, vitals, skills, and progression.
- Combat room management and combat state synchronization.
- Client-driven actions including character actions and combat room management.

## Event Structure

Each WebSocket message follows the general structure:

```json
{
  "type": "EVENT_NAME",
  "payload": { ... }
}
```

- **type**: The name of the event (e.g., `CHARACTER` or `COMBAT_ROOM_CREATE`). These identifiers correspond to the `MessageSenderType` enum for server‑to‑client events and to `MessageReceiverType` for client‑to‑server messages.
- **payload**: The data associated with the event.

The sections below list the known message types; concrete examples appear at the end of this file.

## Server → Client Events

The server sends events to the client to inform it of changes or updates:

**Character Updates**:  
- CHARACTER
- CHARACTER_ACTIONS
- CHARACTER_APPEARANCE
- CHARACTER_BELT
- CHARACTER_EFFECTS
- CHARACTER_EQUIPMENT
- CHARACTER_INVENTORY
- CHARACTER_PROGRESSION
- CHARACTER_SKILLS
- CHARACTER_SKILL_TREES
- CHARACTER_SPELLS
- CHARACTER_STAGE
- CHARACTER_VITALS
- CHARACTER_WALLET

**Merchants**:
- MERCHANT

**Stage Updates**:
- STAGE

**Combat Rooms**
- COMBAT_ROOMS

**Combat**
- COMBAT

## Client → Server Events

The client sends events to the server to perform actions or request changes:

**Character Actions**: 
- CHARACTER_ACTION_SET
- CHARACTER_ITEM_EQUIP
- CHARACTER_ITEM_USE
- CHARACTER_CAST_SPELL
- CHARACTER_SKILL_NODE_BUY
- CHARACTER_APPEARANCE_SET
- CHARACTER_ITEM_BUY
- CHARACTER_ITEM_SELL

**Merchants**:
- MERCHANT_OPEN

**Combat Room Management**: 
- COMBAT_ROOM_CREATE
- COMBAT_ROOM_ENTER
- COMBAT_ROOM_EXIT

## Payload examples

### Server → Client

- **CHARACTER** – complete snapshot of the character state (same format returned by the `/characters` API). Example:
```json
{
  "type": "CHARACTER",
  "payload": {
    "id": 1,
    "name": "Zeldar",
    "appearance": { "body": "slim", "skinTone": "fair", "face": "oval", "ears": "small", "nose": "small", "eyes": "round", "eyeColor": "blue", "mouth": "smile", "hair": "short", "hairColor": "black", "beard": "none" },
    "equipment": { /* ... */ },
    "inventory": [ /* ... */ ],
    "vitals": { "health": 100, "mana": 50, "stamina": 80 },
    /* more fields */
  }
}
```

- **CHARACTER_APPEARANCE** – the character's current appearance and the price of changing it. Sent on login and after every accepted `CHARACTER_APPEARANCE_SET`. `editCost` is `{ "type": "ITEM", "id": ..., "amount": ... }` for an item or `{ "type": <currency type>, "amount": ... }` for a currency (see `GET /currencies`):
```json
{
  "type": "CHARACTER_APPEARANCE",
  "payload": {
    "appearance": { "body": "slim", "skinTone": "fair", "face": "oval", "ears": "small", "nose": "small", "eyes": "round", "eyeColor": "blue", "mouth": "smile", "hair": "short", "hairColor": "black", "beard": "none" },
    "editCost": { "type": "CURRENCY_BASE", "amount": 100 }
  }
}
```

- **CHARACTER_WALLET** – the character's balance per currency `type` (`GET /currencies` lists the currencies). A currency that is missing from the object has a balance of zero:
```json
{
  "type": "CHARACTER_WALLET",
  "payload": { "wallet": { "CURRENCY_BASE": 325 } }
}
```

- **MERCHANT** – a merchant's stock, sent after `MERCHANT_OPEN` and after every purchase or sale. `stock` lists `{ "item": <item>, "cost": <unit price>, "amount": <left> }`: an entry **without** `amount` is always available; an entry with `amount` comes from items other players sold to the hub. `treasury` is the balance, in the base currency, that the hub treasury has left to pay for what the player sells:
```json
{
  "type": "MERCHANT",
  "payload": {
    "hotspot": "general_store",
    "treasury": 120,
    "stock": [
      { "item": { "id": "food_cheese", "name": "Cheese", "price": 5 }, "cost": { "type": "CURRENCY_BASE", "amount": 6 } },
      { "item": { "id": "sword_iron", "name": "Iron Sword", "price": 40 }, "cost": { "type": "CURRENCY_BASE", "amount": 44 }, "amount": 2 }
    ]
  }
}
```

- **COMBAT_ROOMS** – list of available combat instances:
```json
{
  "type": "COMBAT_ROOMS",
  "payload": {
    "combatInstances": [ { "id": "room1", "participants": 2 }, ... ]
  }
}
```

- **CHARACTER_ACTIONS** – the actions of the current hub and the running one. Each entry of `availableActions` is `{ "type", "description", "skillLevel", "art", "options", "selectedOption" }`: `skillLevel` is the character's level in the skill the action uses (the character level for `TRAIN`), `art` is the image id of the action's banner, and `options` lists **every** option of the hub, including the ones the character cannot run yet (those with `minSkillLevel` above `skillLevel`). An option is `{ "id", "minSkillLevel", "duration", "experience", "description", "item" }`, where `id` is unique inside its action and `item`, when the option produces one, is `{ "id", "name", "icon" }` (`icon` is an image id). `currentAction` has the same shape with its `selectedOption`; `counter`/`duration` give the progress of the running cycle.
```json
{
  "type": "CHARACTER_ACTIONS",
  "payload": {
    "availableActions": [
      {
        "type": 3, "description": "Mine for minerals ore", "skillLevel": 0, "art": "action-mining.svg",
        "options": [
          { "id": "break_stone", "minSkillLevel": 0, "duration": 5, "experience": 1, "description": "Break loose stone", "item": { "id": "ore_stone", "name": "Stone", "icon": "ore_stone.svg" } },
          { "id": "mine_copper", "minSkillLevel": 1, "duration": 5, "experience": 1, "description": "Mine copper ore", "item": { "id": "ore_copper", "name": "Copper ore", "icon": "ore_copper.svg" } }
        ]
      }
    ]
  }
}
```

- **CHARACTER_BELT** – the consumable belt, sent on entering the world and whenever a slot changes, is used, or finishes recharging. `slots` has one entry per belt slot: `{ "item", "name", "icon", "cooldown" }`, where `item` is an item id (empty for a free slot; `name` and `icon` are then absent) and `cooldown` is the seconds left until the slot can be used again (`0` when ready; it counts down on the server, so a client can animate it from the value it receives and the server sends `0` when it ends). `cooldownSeconds` is the full recharge. The belt only points at items: how many are left is the amount in `CHARACTER_INVENTORY`.
```json
{
  "type": "CHARACTER_BELT",
  "payload": {
    "belt": {
      "cooldownSeconds": 5,
      "slots": [
        { "item": "food_cheese", "name": "Cheese", "icon": "food_cheese.svg", "cooldown": 3.2 },
        { "item": "", "cooldown": 0 },
        { "item": "", "cooldown": 0 }
      ]
    }
  }
}
```

- **COMBAT** – current combat state when inside a room. Each entry of `creatures` carries `id`, `name`, `size`, `combat`, `vitals` and `art`:
```json
{
  "id": 1,
  "name": "Hollow Wolf Pup",
  "size": "medium",
  "art": {
    "viewBox": [ -40, -64, 80, 64 ],
    "layers": [
      { "id": "tail", "image": "creature-wolf_pup-tail" },
      { "id": "body", "image": "creature-wolf_pup-body" }
    ]
  }
}
```
`size` is one of `tiny`, `small`, `medium`, `large`, `huge`. `art.viewBox` is `[ x, y, width, height ]` in world units (the creature stands on the origin, a character is 160 units tall) and `art.layers` is the drawing order, back to front. Each `image` is an id served at `GET /image/<image>`, drawn over the whole box.

### Client → Server

- **CHARACTER_ACTION_UPDATE** – request to start or change an action. `option` is the `id` of one of the options of that action in `CHARACTER_ACTIONS`; the server ignores the request when the option does not exist or the character's `skillLevel` is below its `minSkillLevel`. The `idle` option of the `IDLE` action stops whatever is running:
```json
{
  "type": "CHARACTER_ACTION_SET",
  "payload": {
    "type": 3,
    "option": "mine_copper"
  }
}
```

- **CHARACTER_BELT_SET** - request to put an item on a belt slot, or to empty it with an empty `item`. The item must be usable and in the bag; if it was on another slot it moves:
```json
{
  "type": "CHARACTER_BELT_SET",
  "payload": {
    "slot": 0,
    "item": "food_cheese"
  }
}
```

- **CHARACTER_BELT_USE** - request to use the item of a belt slot. It consumes one from the bag, applies its effect and starts the recharge of that slot. Ignored while the slot recharges, is empty or the bag has none left; it works in and out of combat and does not delay the attack:
```json
{
  "type": "CHARACTER_BELT_USE",
  "payload": {
    "slot": 0
  }
}
```

- **CHARACTER_ITEM_EQUIP** - request to equip item:
```json
{
  "type": "CHARACTER_ITEM_EQUIP",
  "payload": {
    "item": "sword_iron",
    "slot": "WEAPON"
  }
}
```
An empty `item` unequips the slot.

- **CHARACTER_ITEM_USE** - request to use item:
```json
{
  "type": "CHARACTER_ITEM_USE",
  "payload": {
    "item": "food_cheese"
  }
}
```

- **CHARACTER_CAST_SPELL** – cast a known spell during a combat round (see [Spells](#spells)):
```json
{
  "type": "CHARACTER_CAST_SPELL",
  "payload": { "id": "lightning_bolt" }
}
```

- **CHARACTER_SKILL_NODE_BUY** – spend skill points on one rank of a skill tree node (see [Skill trees](#skill-trees)):
```json
{
  "type": "CHARACTER_SKILL_NODE_BUY",
  "payload": { "skill": "SWORD_MASTERY", "node": "sharp_edge" }
}
```

- **CHARACTER_APPEARANCE_SET** – change the appearance for the price in `CHARACTER_APPEARANCE`. All eleven ids are required (the whole appearance, not only what changes) and must exist in the `GET /appearance` catalog:
```json
{
  "type": "CHARACTER_APPEARANCE_SET",
  "payload": {
    "appearance": { "body": "slim", "skinTone": "fair", "face": "oval", "ears": "small", "nose": "small", "eyes": "round", "eyeColor": "blue", "mouth": "smile", "hair": "long", "hairColor": "red", "beard": "short" }
  }
}
```
The salon only changes the fields listed in `salonFields` of the catalog (hair, hair color and beard); every other field must keep its current id. The server ignores the message (no error message is sent) unless the character is in a hub with a `SALON` hotspot, the ids are valid, only salon fields differ from the current appearance, something did change and the character can pay. On success it charges the price, sends `CHARACTER_WALLET` and `CHARACTER_APPEARANCE`, and the new look shows up in `COMBAT` from the next tick.

- **MERCHANT_OPEN** – ask for the stock of a merchant. `hotspot` is the id of a `MERCHANT` hotspot of the current hub; the server answers with `MERCHANT` (and ignores the message if the hub has no such merchant):
```json
{
  "type": "MERCHANT_OPEN",
  "payload": { "hotspot": "general_store" }
}
```

- **CHARACTER_ITEM_BUY** – buy an item from a merchant. `hotspot` is the id of a `MERCHANT` hotspot of the current hub, `item` is one of the ids in the `stock` of its `MERCHANT` message and `amount` is at least 1:
```json
{
  "type": "CHARACTER_ITEM_BUY",
  "payload": { "hotspot": "general_store", "item": "food_cheese", "amount": 1 }
}
```
The server ignores the message (no error message is sent) unless the character is in a hub with that merchant, the merchant sells the item (and, for an item with an `amount` in the stock, has at least that many), the amount is valid and the character can pay `amount` times the unit price in the `stock` entry. On success it charges the price, sends `CHARACTER_WALLET`, `CHARACTER_INVENTORY` and a fresh `MERCHANT`. What the character pays is added to the treasury of the hub.

- **CHARACTER_ITEM_SELL** – sell items from the bag to a merchant, for the item's `price` (no markup):
```json
{
  "type": "CHARACTER_ITEM_SELL",
  "payload": { "hotspot": "general_store", "item": "sword_rusty", "amount": 1 }
}
```
The server ignores the message unless the character is in a hub with that merchant, the merchant does not already sell the item (a merchant does not buy what it sells), the item has a `price`, the bag holds the amount (an equipped item is not in the bag) and the **treasury of the hub can pay the whole total**: there is no partial purchase. On success the character loses the items and receives the currency (`CHARACTER_INVENTORY`, `CHARACTER_WALLET`), the items join the extra stock of the hub, and a fresh `MERCHANT` is sent.

- **COMBAT_ROOM_CREATE** – payload is an empty object `{}`.

- **COMBAT_ROOM_ENTER** – provide the target room id:
```json
{
  "type": "COMBAT_ROOM_ENTER",
  "payload": { "roomId": "room1" }
}
```

- **COMBAT_ROOM_EXIT** – simply send `{}`.

## Combat rooms

A combat room goes through three states, sent in `COMBAT` as `state`:

1. `WAITING` – characters can join (`COMBAT_ROOM_ENTER`) and each one marks `COMBAT_ROOM_READY { "ready": true|false }`. The round starts as soon as every living character is ready. Only `WAITING` rooms appear in `COMBAT_ROOMS`.
2. `RUNNING` – the stage's creatures are spawned once and nobody else can join. Resting vitals regeneration is paused for the fighters.
3. `FINISHED` – the round ended with `result` `VICTORY` (all creatures dead; loot and experience are granted) or `DEFEAT` (all characters dead). After a rest period (`combat.restSeconds`) the room closes and the characters leave it.

`COMBAT_ROOM_AUTO { "enabled": true|false }` toggles **auto repeat** for the character (`character.combat.autoRepeat`, also valid outside a room). While every character in a room has it on, a victory sends the room back to `WAITING` with everyone already ready, so a solo player keeps farming without clicking. Each character in `COMBAT` also carries `ready`.

## Spells

`CHARACTER_CAST_SPELL` only works while the character is in a `RUNNING` combat room, and is ignored when the spell is unknown to the character, still cooling down, costs more mana than the character has, has no bought node in its skill tree, needs an equipped item of its skill line (any item in the weapon or offhand slot whose category has that skill, such as a spellbook or a staff) that the character does not wear, or has no valid target. Every spell belongs to a skill (`skill` in `CHARACTER_SPELLS`), a character learns it by buying its node in that skill's tree, and a successful cast grants experience in that skill. A `damage` spell hits the first living creature and a `heal` spell restores the caster's health. The cost is paid and the cooldown starts only when the cast succeeds; the result shows up in the next `COMBAT`, `CHARACTER_VITALS` and `CHARACTER_SPELLS`.

In `CHARACTER_SPELLS`, `cooldown` and `count` are in **ticks**: the spell is ready when `count >= cooldown`. `cooldownSeconds` is the same recharge in seconds, so a client shows the time left as `cooldownSeconds * (cooldown - count) / cooldown` without knowing the tick rate. While any spell is cooling down the server sends `CHARACTER_SPELLS` on every tick.

## Skill trees

Every level of a skill gives one point to spend on the tree of **that** skill. `CHARACTER_SKILL_TREES` carries one entry per skill that has a tree, sent when entering the world, after each purchase and whenever a skill levels up:

```json
{
  "trees": [
    {
      "skill": "SWORD_MASTERY", "level": 6, "points": 2,
      "ranks": { "sharp_edge": 3 },
      "tree": {
        "branches": [ { "id": "offense", "name": "Offense" } ],
        "nodes": [ { "id": "sharp_edge", "branch": "offense", "name": "Sharp Edge", "description": "...",
                     "effect": "ATTACK_BONUS", "minSkillLevel": 1, "maxRank": 5, "cost": 1, "requires": [ { "node": "other", "rank": 2 } ],
                     "valuePerRank": 0.2 } ]
      }
    }
  ]
}
```

`points` is the skill level minus the points already spent. `effect` is `ATTACK_BONUS`, `DEFENSE_BONUS` or `SPELL`; a spell node has `spell` (a spell id) instead of `valuePerRank`. `CHARACTER_SKILL_NODE_BUY` buys one rank and is ignored unless the node exists, is below its `maxRank`, the skill level reaches `minSkillLevel`, every `requires` entry is met and there are enough `points`. Buying a spell node teaches the spell (`CHARACTER_SPELLS`). Bonus nodes (`ATTACK_BONUS`, `DEFENSE_BONUS`) add `valuePerRank` times the rank to the character's attack or defense in combat, **only while an item of that skill is equipped** (the weapon of that skill, or an item of its line in the weapon or offhand slot). There is no refund.

## Equipment

`CHARACTER_EQUIPMENT` carries one entry per slot (`helmet`, `armor`, `leg`, `boot`, `weapon`, `offhand`, `amulet`, `ring`) plus `slots`, the slot definitions of the world: `[ { "id": "WEAPON", "name": "Weapon", "categories": [ "AXE", "DAGGER", "SWORD" ] }, ... ]`. `CHARACTER_ITEM_EQUIP` is ignored when the item's category is not accepted by the slot. Items carry `usable`, which tells whether `CHARACTER_ITEM_USE` can consume them.

The payload also carries `outfit`, the art of the equipped items that is drawn on the character: `{ "<layer>": "<image id>" }`, with layers among `helmet`, `torso`, `arms`, `legs`, `boots`, `weapon` and `offhand`. Each image id is served by `GET /image/{id}`. The same `outfit` object is part of every character entry of `COMBAT`, next to `appearance`, so the client can draw the equipment of the other members of the party.

## Combat stats and effects

`CHARACTER_COMBAT` carries `{ "combat": { "inCombat", "autoRepeat", "attack", "defense", "attackBonus", "defenseBonus", "attackInterval", "attackCounter", "attackDuration" } }`. `attack` is the base of 1 plus the gear and half a point per level of the weapon skill; `defense` is the gear. `attackBonus` and `defenseBonus` are what the skill tree adds, only counting nodes whose skill is active with the equipped items; the blow uses `attack + attackBonus` and the defense of a target is `defense + defenseBonus`. `attackInterval` is the seconds between blows. It is sent on login and whenever the gear, a skill level or a skill node changes.

`CHARACTER_EFFECTS` carries `{ "effects": [ { "source", "sourceName", "health", "mana", "stamina", "duration", "remaining" } ] }`: a timed effect (food) that adds `health`, `mana` and `stamina` every second. `duration` is the total and `remaining` the time left **when the message was sent**, both in seconds. The server only sends the list when an effect starts, stacks (same `source`: the duration grows) or ends, so a client counts `remaining` down by itself until the next message. An empty `effects` array means nothing is active.

## Hubs

Each character is in one hub (a city) and has its own stage progress per hub. Hubs are linked by routes; a hub with an unlock must be unlocked once (level and cost, paid once per character) before the character can travel to it.

Server → Client:

- **HUB** – the current hub: `{ "hub": { "id", "name", "description", "scene", "hotspots" } }`. Sent on entering the world and after travelling. `scene` is optional and may hold `layers` (the backdrop, back to front: `[ { "image", "parallax", "front" } ]`, each `image` an id such as `bg-dawnwick_sky`; `front` layers are drawn over the buildings and the hero, `parallax` from `-1` to `1` is how far the layer follows the pointer) and `hero` (`{ "x", "y" }`, where the hero's feet stand). Each hotspot is a clickable point of the hub scene: `{ "id", "type", "label", "caption", "x", "y", "tone" }`. `type` is one of `TRAIN`, `MINING`, `WOODCUTTING`, `FISHING`, `HERBALISM` (activities), `COMBAT`, `MAP`, `HERO`, `BAG`, `SALON` or `MERCHANT`. The server also derives from it a `screen` (the screen the hotspot opens: `training`, `mining`, `woodcutting`, `fishing`, `herbalism`, `combat`, `map`, `hero`, `bag`, `salon` or `shop`) and, for the activities, an `actionType` (an action type; show the hotspot only while the character has that action). A hotspot may carry `screenArt`, an image id for the banner of its screen; an activity without it uses the `art` of its action in `CHARACTER_ACTIONS`. A hotspot may also carry `art` (an image id such as `bld-copper_mine`) and `scale`; then `x`/`y` is the bottom-center of that building in the 1280 x 900 scene, otherwise it is the center of the marker. Image ids are fetched with `GET /image/{id}` and are SVG files.
- **WORLD_MAP** – the hubs the character has discovered (unlocked, or linked to an unlocked hub) and the links between them. Each hub has `completed`: the character has finished every stage the hub has *now* (it turns `false` again if a stage is added later). Sent on entering the world, after travelling or unlocking, and as the answer to `WORLD_MAP_GET`:
```json
{
  "type": "WORLD_MAP",
  "payload": {
    "width": 1500,
    "height": 1500,
    "hubs": [
      {
        "id": "lantern_crossroads",
        "name": "Lantern Crossroads",
        "description": "...",
        "x": 520,
        "y": 310,
        "current": false,
        "adjacent": true,
        "unlocked": false,
        "completed": false,
        "features": [ "COMBAT", "MERCHANT" ],
        "unlock": {
          "minLevel": 1,
          "cost": [],
          "requires": [ { "hub": "dawnwick", "hubName": "Dawnwick", "stage": 6, "met": false } ]
        }
      }
    ],
    "links": [ { "from": "dawnwick", "to": "lantern_crossroads" } ]
  }
}
```

`width` and `height` are the size of the map plane (it differs per world), and `x`/`y` are positions inside it. `current` marks the character's hub; `adjacent` tells whether the hub is linked to it (only linked hubs can be unlocked or travelled to). `features` lists the hotspot types of the hub worth showing on the map, to draw icons: the activities (`TRAIN`, `MINING`, `WOODCUTTING`, `FISHING`, `HERBALISM`, `COMBAT`), `SALON` and `MERCHANT`, once each. `unlock` is present only while the hub is locked; `requires[].met` tells whether that stage is already completed.

Client → Server:

- **WORLD_MAP_GET** – asks for a fresh `WORLD_MAP` (no payload). Send it when the map is opened, since completing a stage can unlock a requirement without any other message.
- **CHARACTER_HUB_UNLOCK** – needs a string `hub`, a hub linked to the current one. Pays the cost and unlocks it. Ignored if the level is too low, a required stage is not completed, the cost cannot be paid or the hub is already unlocked.
- **CHARACTER_HUB_TRAVEL** – needs a string `hub`, a hub linked to the current one. Moves the character to an unlocked hub, resuming the stage it had there.

## Connection

The handshake validates, in this order: the session, the `character` query parameter, that the session's user owns the character, and that the character is not already online. Only then is the connection registered and the character queued to enter the world. On failure the server sends one JSON error and closes the socket:

| Error | Meaning |
| --- | --- |
| `missing_session` | No session in the header or `sid` parameter. |
| `invalid_session` | The session does not exist or has expired. |
| `missing_character` | The `character` parameter is absent. |
| `invalid_character` | The parameter is not a positive integer, or the user does not own the character. |
| `character_already_online` | Another connection already holds this character. |
| `enter_world_failed` | The world refused the character (for example, the session already has another character in the world). |

## Client message validation

Client messages are validated at the edge and silently dropped (and logged) when invalid:

- The message must be at most 4096 bytes, a JSON object, with a string `type` that is a known client event.
- `payload` must be an object (a missing or null payload is treated as `{}`).
- Required fields per event: `CHARACTER_ACTION_SET` needs integer `type` and `minSkillLevel` (the option to run); `CHARACTER_ITEM_EQUIP` needs string `item` and `slot`; `CHARACTER_ITEM_USE` needs string `item`; `CHARACTER_CAST_SPELL` needs string `id`; `CHARACTER_SKILL_NODE_BUY` needs strings `skill` and `node`; `COMBAT_ROOM_ENTER` needs string `roomId`; `COMBAT_ROOM_READY` needs boolean `ready`; `COMBAT_ROOM_AUTO` needs boolean `enabled`; `CHARACTER_HUB_UNLOCK` and `CHARACTER_HUB_TRAVEL` need string `hub`; `WORLD_MAP_GET` needs nothing.

Accepted messages are not applied immediately: the server queues them and applies them at the start of its next tick, in arrival order.

## Time units

Static definitions are in **seconds**: the `duration` of an action option and of an item effect. Runtime progress fields are in **server ticks** and only make sense as a ratio: `counter`/`duration` in `CHARACTER_ACTIONS` and `attackCounter`/`attackDuration` in the combat payloads.
