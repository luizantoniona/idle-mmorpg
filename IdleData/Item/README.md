# 🗡️ Item

Defines every item that may exist in the world.

## Structure

- `items.json` – `{ "items": [ "weapon/sword_iron", ... ] }`, paths relative to
  this folder without `.json`.
- `categories.json` – the item categories of the world (see below).
- `slots.json` – the equipment slots and which categories each accepts.
- Items are grouped in folders by whatever makes sense for the world (here:
  `consumable/`, `diverse/`, `equipment/`, `offhand/`, `weapon/`). Each item
  is a JSON file plus its icon next to it. There are no tool items or tool
  slots: gathering depends only on skills.

## Categories

Categories are **data**, not code: a world defines its own. A category can
have behaviour flags:

```json
{
    "categories": [
        { "id": "FOOD", "usable": true },
        { "id": "SWORD", "skill": "SWORD_MASTERY", "attackSpeed": 3.0 },
        { "id": "SHIELD", "skill": "SHIELD_MASTERY", "blocks": true }
    ]
}
```

- `id` – unique category name, referenced by items and slots.
- `skill` *(optional)* – skill trained by using an item of this category in
  combat. It must be a skill id known to the server. It is also the skill line
  whose spells an equipped item of this category allows the character to cast,
  whatever the item is (a spellbook such as `TOME_INVOCATION`, a staff, a
  wand...).
- `attackSpeed` *(optional)* – seconds between attacks; set it on weapon
  categories. Without it the category is not a weapon.
- `blocks` *(optional)* – items of this category can block hits when they are
  equipped in the offhand slot (uses `skill` for the block chance).
- `usable` *(optional)* – items can be consumed from the inventory.

## Slots

The equipment slots themselves (`HELMET`, `ARMOR`, `LEG`, `BOOT`, `WEAPON`,
`OFFHAND`, `AMULET`, `RING`) are fixed by the server. `slots.json` gives each
one a display `name` and the categories it accepts; the server refuses to
equip an item whose category is not accepted by the slot.

```json
{ "slots": [ { "id": "WEAPON", "name": "Weapon", "categories": [ "AXE", "DAGGER", "SWORD" ] } ] }
```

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
- `type` – free text used only to group items (it has no behaviour). Must
  not be empty.
- `category` – an `id` from `categories.json`. It decides the slot the item
  fits, the trained skill and the attack speed.
- `name`, `description`, `icon`, `price`.
- `bonus` – `{ "skill": "MINING", "value": 1 }`; empty when there is none.
- `combat` – `{ "attack": 2.0, "defense": 0.0 }`; used by equipment, weapons
  and off-hands.
- `effects` – used by consumables: `health`, `mana` and `stamina` are applied
  **every second** for `duration` **seconds**.

## Editing tips

- Add the item path to `items.json`.
- An item with an empty `type` or a `category` that is not in
  `categories.json` is skipped (logged at boot). A slot that lists an unknown
  category logs a warning.
- The icon file name must be unique across all modules.
