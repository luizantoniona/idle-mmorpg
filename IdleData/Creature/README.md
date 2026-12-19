# 🐾 Creature

Creature definitions used by stages and combat.

## Structure

- `creatures.json` – groups creature ids by race:

```json
{
    "races": [
        { "race": "animal", "creatures": [ "field_rat", "wild_boar" ] },
        { "race": "fey", "creatures": [ "briar_sprite" ] }
    ]
}
```

- `creatures/<race>/<id>/<id>.json` – one folder per creature, with its JSON and
  one SVG per art layer. The folder and file name must be the creature `id`.

## Races

The race is the folder and the grouping in `creatures.json`. It is the base for
the resistances, vulnerabilities and immunities planned for combat (nothing reads
it yet), so pick it by biology, not by where the creature lives.

| Race | What fits |
| ---- | --------- |
| `animal` | Natural vertebrates: rat, crow, toad, boar, wolf |
| `arthropod` | Insects and crustaceans: beetle, crab |
| `fey` | Sprites and other creatures of the wild magic |
| `humanoid` | People and people-shaped enemies: bandits |

Adding a race is only a new entry in `creatures.json` and a new folder; the server
does not keep a fixed list yet. `beast` is kept free for monstrous creatures.

## Creature schema

```json
{
    "id": "wolf_pup",
    "name": "Hollow Wolf Pup",
    "description": "A grey wolf pup from the Hollow Wood.",
    "size": "medium",
    "art": {
        "viewBox": [ -40, -64, 80, 64 ],
        "layers": [
            { "id": "tail", "file": "tail.svg" },
            { "id": "back_legs", "file": "back_legs.svg" },
            { "id": "body", "file": "body.svg" },
            { "id": "front_legs", "file": "front_legs.svg" },
            { "id": "head", "file": "head.svg" }
        ]
    },
    "experience": 5,
    "vitals": { "health": 10, "mana": 3, "stamina": 5 },
    "combat": { "attack": 3.0, "defense": 2.0, "speed": 1.5 },
    "loot": [
        { "id": "food_meat", "chance": 0.2, "minAmount": 1, "maxAmount": 1 }
    ]
}
```

### Fields

- `size` – `tiny`, `small`, `medium`, `large` or `huge`. Required; the server refuses
  the creature otherwise. Only informs the client for now.
- `art.viewBox` – `[ x, y, width, height ]` in **world units**, shared by every layer.
  The origin is where the creature stands (feet on `y = 0`, centred on `x = 0`) and
  creatures face left. A character is `120 x 160` (`-60 -160 120 160`), so use that
  box for humanoids and NPCs of the same build and scale everything else against it.
  Small creatures are drawn a bit larger than life so they stay readable (a rat is
  about 36 units wide, a wolf pup 80, a boar 100).
- `art.layers` – drawing order, **back to front**. `id` names the part (`head`, `tail`,
  `left_claw`…), `file` is an SVG in the creature folder whose `viewBox` and
  `width`/`height` match `art.viewBox`. At least one layer is required, and a missing
  file refuses the creature. Parts are layers so they can be animated or swapped
  separately later; for now the client draws them stacked and animates the whole.
- `experience` – XP shared by the characters in the fight when it dies.
- `vitals` – starting health, mana and stamina.
- `combat.attack`, `combat.defense` – combat stats.
- `combat.speed` – **seconds** between attacks.
- `loot` – each entry is rolled independently per character: `chance` is
  `0.0`–`1.0`, the amount is random between `minAmount` and `maxAmount`. An
  item entry has an `id`; a currency entry has a `type` instead (`CURRENCY_BASE`, see
  `Configuration`) and goes straight to the character's wallet, for example
  `{ "type": "CURRENCY_BASE", "chance": 0.8, "minAmount": 1, "maxAmount": 3 }`. By design
  only creatures that plausibly carry money (humanoids) drop currency; animals and
  other creatures drop items only, and an empty list (`"loot": []`) is valid.

## Editing tips

- Add the creature id under its race in `creatures.json`.
- The creature `id` is what stages and objectives refer to.
- Layer images are served as `creature-<id>-<layer id>`.
- Check a new creature rendered next to a character (the layers stacked at the same
  scale) before keeping it: proportions are the point of the shared world units.
