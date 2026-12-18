# ⚙️ Configuration

Global values read by the server at startup. Changing them requires a restart.

## Structure

- `configuration.json` – the settings object.
- `logo/` – the logo served to clients at `/image/logo`, and the optional
  square icon served at `/image/icon` (browser tab icon). PNG, JPEG, GIF and
  SVG are supported; the content type follows the file extension.

## Schema

```json
{
    "server": {
        "tickRate": 20,
        "logo": "logo/logo.svg",
        "icon": "logo/icon.svg"
    },
    "currencies": [
        { "type": "CURRENCY_BASE", "name": "Immols", "symbol": "$iMo", "icon": "icon" }
    ],
    "newCharacter": {
        "hub": "dawnwick",
        "equipment": [ "sword_rusty", "shield_wooden" ],
        "items": [
            { "id": "food_cheese", "amount": 3 }
        ]
    },
    "rates": {
        "progression": {
            "baseExperience": 100,
            "growthRate": 1.05
        },
        "levelUp": {
            "health": 10,
            "mana": 10,
            "stamina": 10
        },
        "combat": {
            "restSeconds": 5
        },
        "appearance": {
            "editCost": { "type": "CURRENCY_BASE", "amount": 100 }
        }
    }
}
```

### Fields

- `server.tickRate` – world updates per second. Content is written in seconds,
  so changing this does not change the game pace.
- `server.logo` – logo path relative to this folder.
- `server.icon` – square emblem used as the browser tab icon, path relative to
  this folder; optional, defaults to `server.logo`.
- `currencies` – the game's currencies, shown by the client with their `name`,
  `symbol` and `icon` (an image id; `icon` is the server icon served at
  `/image/icon`). A currency is identified by its `type`, `CURRENCY_BASE` or
  `CURRENCY_PREMIUM`, and there is **at most one currency per type** (so "the premium
  currency" is never ambiguous); `CURRENCY_BASE` is the currency of item prices. If
  there is no `CURRENCY_BASE`, a default one is added (logged at boot); a second
  currency of a type already taken, or a missing or unknown `type`, is ignored (logged).
  The type is how loot, rewards, hub costs and `rates.appearance.editCost` refer to a
  currency, and it is the key of each character's saved balance, so these names must
  not change.
- `newCharacter.hub` – id of the hub where new characters start (and where a
  character whose saved hub no longer exists is placed). It must be a hub listed
  in `World/world.json`; an unknown one is logged at boot and the first hub of
  `world.json` is used instead.
- `newCharacter.equipment` – item ids a new character starts **equipped** with.
  Each goes to the slot of its item type, so two items for the same slot, an
  unknown item or one that cannot be equipped are logged and skipped.
- `newCharacter.items` – items a new character starts with in the bag, each with
  an `amount` (at least 1). Currencies are not items; they cannot be listed here.
  Only characters created after the change are affected.
- `rates.progression.baseExperience` / `growthRate` – character level curve.
- `rates.levelUp` – maximum health, mana and stamina gained per level.
- `rates.combat.restSeconds` – seconds a combat room waits after a round
  ends (vitals regenerate meanwhile) before it repeats or closes; optional,
  default `5`.
- `rates.appearance.editCost` – price of changing the appearance at a `SALON`
  hotspot: `{ "type": "CURRENCY_BASE", "amount": 100 }` for a currency, or `{ "type": "ITEM",
  "id": "...", "amount": 1 }` for an item. A missing or invalid cost makes the edit
  free (logged at boot).

Balancing numbers that are still hardcoded in the server (such as vitals
regeneration) are meant to move here.
