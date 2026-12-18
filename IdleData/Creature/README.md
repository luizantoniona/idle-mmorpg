# 🐾 Creature

Creature definitions used by stages and combat.

## Structure

- `creatures.json` – groups creature ids by type:

```json
{
    "types": [
        { "type": "beast", "creatures": [ "field_rat", "wild_boar" ] },
        { "type": "fey", "creatures": [ "briar_sprite" ] }
    ]
}
```

- `creatures/<type>/<id>.json` – one file per creature, next to its icon
  (`.gif` or `.svg`). The file name must be the creature `id`.

## Creature schema

```json
{
    "id": "field_rat",
    "name": "Field Rat",
    "description": "A bold rat that raids the granaries of Dawnwick.",
    "icon": "field_rat.svg",
    "experience": 3,
    "vitals": { "health": 3, "mana": 3, "stamina": 3 },
    "combat": { "attack": 1.0, "defense": 2.0, "speed": 1.0 },
    "loot": [
        { "id": "food_cheese", "chance": 0.1, "minAmount": 1, "maxAmount": 1 }
    ]
}
```

### Fields

- `experience` – XP shared by the characters in the fight when it dies.
- `vitals` – starting health, mana and stamina.
- `combat.attack`, `combat.defense` – combat stats.
- `combat.speed` – **seconds** between attacks.
- `loot` – each entry is rolled independently per character: `chance` is
  `0.0`–`1.0`, the amount is random between `minAmount` and `maxAmount`. An
  item entry has an `id`; a currency entry has a `type` instead (`CURRENCY_BASE`, see
  `Configuration`) and goes straight to the character's wallet, for example
  `{ "type": "CURRENCY_BASE", "chance": 0.8, "minAmount": 1, "maxAmount": 3 }`. By design
  only creatures that plausibly carry money (humanoids) drop currency; beasts and
  other creatures drop items only, and an empty list (`"loot": []`) is valid.

## Editing tips

- Add the creature id under its type in `creatures.json`.
- The creature `id` is what stages and objectives refer to.
- The type is only organisational (folder and grouping).
