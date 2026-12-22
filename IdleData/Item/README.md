# 🗡️ Item

Defines every item that may exist in the world, grouped by **item type**. A type
is one file that holds what its items share: the equipment slot, the attack
speed, the mastery (skill line), the spells of that line and the items
themselves.

## Structure

- `items.json` – `{ "types": [ "sword/sword", ... ] }`, paths relative to this
  folder without `.json`.
- `<type>/<type>.json` – one folder per type, with the type file and the icons
  of its items and spells next to it.
- `slots.json` – the equipment slots with their display `name`.

There are no tool items or tool slots: gathering depends only on skills.

## Type schema

```json
{
    "id": "SWORD",
    "slot": "WEAPON",
    "attackSpeed": 3.0,
    "mastery": {
        "id": "SWORD_MASTERY",
        "name": "Sword Mastery",
        "description": "Increase your accuracy with swords.",
        "category": "weapon",
        "experience": { "base": 100, "growth": 1.05 },
        "milestone": {},
        "tree": { "branches": [], "nodes": [] }
    },
    "spells": [],
    "items": [
        {
            "id": "sword_rusty",
            "name": "Rusty Sword",
            "description": "A pitted blade left in a Dawnwick barn.",
            "icon": "sword_rusty.svg",
            "price": 5,
            "combat": { "attack": 2.0, "defense": 0.0 }
        }
    ]
}
```

### Type fields

- `id` – unique, stable. It is also the `category` every item of the type
  carries in the network messages.
- `slot` *(optional)* – the equipment slot an item of this type fits (an `id`
  from `slots.json`). Without it the type cannot be equipped (food, ores, fish).
  The server refuses to equip an item in a slot other than its type's.
- `attackSpeed` *(optional)* – seconds between attacks; set it on weapon types.
  An item may override it with its own `attackSpeed`.
- `blocks` *(optional)* – items of this type can block hits when equipped in the
  offhand slot (uses the mastery for the block chance).
- `usable` *(optional)* – items can be consumed from the inventory.
- `mastery` *(optional)* – the skill line of the type, see below.
- `spells` *(optional)* – spells of that line, see below. Needs a `mastery`.
- `items` – the items of the type (can be empty).

### Item fields

- `id` – unique across **all** types, stable.
- `name`, `description`, `icon`, `price` (in the **base currency**, see
  `Configuration`).
- `attackSpeed` *(optional)* – replaces the type's.
- `layers` *(optional)* – the art drawn on the character while the item is
  equipped: layer name → SVG file next to the type file, e.g.
  `{ "weapon": "sword_rusty_worn.svg" }`. The layers a slot accepts are
  `HELMET`: `helmet`; `ARMOR`: `torso`, `arms`; `LEG`: `legs`; `BOOT`: `boots`;
  `WEAPON`: `weapon`; `OFFHAND`: `offhand` (amulets and rings are not drawn).
  Every SVG uses the same `viewBox="-60 -160 120 160"` as the appearance layers
  (feet at the origin, right hand at about `26, -66`); a `weapon` is drawn
  pointing up and the client turns it around the hand in the battle pose. An
  unknown layer or an unreadable file is logged at boot and skipped. The file
  name must be unique across all modules.
- `bonus` – `{ "skill": "MINING", "value": 1 }`; leave out when there is none.
- `combat` – `{ "attack": 2.0, "defense": 0.0 }`; used by equipment, weapons and
  off-hands.
- `effects` – used by consumables: `health`, `mana` and `stamina` are applied
  **every second** for `duration` **seconds**.

## Mastery

A **mastery** is the skill a character trains by using items of the type (Sword
Mastery, Shield Mastery, Invocation...). It is a skill like any other, with the
same fields as in `Skill/README.md` (`id`, `name`, `description`, `category`,
`experience`, `milestone`, optional `tree`), but it lives inside the type.

- The mastery `id` must be a skill known to the server; a new one needs server
  code. Skills with no item (gathering, vitals) stay in `Skill/`.
- It is also the **skill line the type enables**: an equipped item of the type
  (weapon or offhand) lets the character cast the line's spells, and the
  mastery's tree bonuses only count while such an item is equipped. Any item
  works (spellbook, staff, wand...); nothing is specific to spellbooks.
- A type without `mastery` trains no skill (food, ore, rings...).
- `FIST_MASTERY` is the mastery used when no weapon is equipped; its type has no
  `slot` and no items.

## Spells

A type with a mastery may declare the spells of that line:

```json
"spells": [
    {
        "id": "lightning_bolt",
        "name": "Lightning Bolt",
        "description": "Strikes the target with a bolt of lightning.",
        "icon": "lightning_bolt.gif",
        "type": "attack",
        "manaCost": 10,
        "cooldown": 5,
        "effect": { "type": "damage", "value": 10 }
    }
]
```

- The spell belongs to the type's mastery; there is no `skill` field. A
  character learns it by buying a `SPELL` node of the mastery tree whose
  `effect.spell` is the spell id. A spell that is in no tree cannot be learned,
  and a `SPELL` node of another type's spell is reported at boot.
- `type` – free text (`attack`, `healing`); only the `effect` decides what the
  spell does.
- `manaCost` – mana paid when the cast succeeds.
- `cooldown` – seconds.
- `effect.type` – `damage` (hits the first living creature) or `heal` (restores
  the caster's health); any other value makes the spell uncastable. `value` is
  the amount.
- Casting grants experience in the mastery, like a weapon hit does.

## Slots

The equipment slots themselves (`HELMET`, `ARMOR`, `LEG`, `BOOT`, `WEAPON`,
`OFFHAND`, `AMULET`, `RING`) are fixed by the server. `slots.json` only gives
each one a display `name`; which types fit a slot comes from the types'
`slot`.

## Editing tips

- Add a type to `items.json`; add an item to the `items` of its type.
- A type with an empty or duplicated `id`, an item without `id` or with an id
  that already exists, a `mastery` with an unknown id and a `slot` that is not
  in `slots.json` are logged at boot (the offending entry is skipped).
- The icon file name must be unique across all modules.
