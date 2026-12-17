# 🗡️ idle-mmorpg-item

Defines every item that may exist in the world.

## Structure

- `items.json` – `{ "items": [ "weapon/sword_iron", ... ] }`, paths relative to
  this folder without `.json`.
- One folder per item `type` (`consumable/`, `diverse/`, `equipment/`,
  `offhand/`, `weapon/`). Each item is a JSON file plus its icon next to it.
  There are no tool items or tool slots: gathering depends only on skills.

## Item schema

```json
{
    "id": "food_cheese",
    "type": "CONSUMABLE",
    "category": "FOOD",
    "name": "Cheese",
    "description": "A simple chunk of cheese.",
    "icon": "food_cheese.gif",
    "price": 5,
    "bonus": {},
    "combat": {},
    "effects": {
        "duration": 10,
        "health": 1,
        "mana": 1,
        "stamina": 1
    }
}
```

### Fields

- `id` – unique, stable identifier.
- `type` – one of `CONSUMABLE`, `DIVERSE`, `EQUIPMENT`, `OFFHAND`,
  `WEAPON`.
- `category` – one of `FOOD`, `POTION`, `MATERIAL`, `ORE`, `HELMET`, `ARMOR`,
  `LEG`, `BOOT`, `AMULET`, `RING`, `SHIELD`, `AXE`, `DAGGER`, `SWORD`. The weapon category decides
  the trained skill and the attack speed.
- `name`, `description`, `icon`, `price`.
- `bonus` – `{ "skill": "MINING", "value": 1 }`; empty when there is none.
- `combat` – `{ "attack": 2.0, "defense": 0.0 }`; used by equipment, weapons
  and off-hands.
- `effects` – used by consumables: `health`, `mana` and `stamina` are applied
  **every second** for `duration` **seconds**.

## Editing tips

- Add the item path to `items.json`.
- `type` and `category` must be values listed above, otherwise the item is
  skipped.
- The icon file name must be unique across all modules.
