# 🗺️ idle-mmorpg-world

The world is an ordered list of stages. A character is in one stage, completes
its objectives and moves to the next level.

## Structure

- `world.json` – `{ "stages": [ "stages/1", ... ] }`.
- `stages/<n>.json` – one file per stage.

## Stage schema

```json
{
    "level": 5,
    "creatures": [
        { "id": "rat", "amount": 3 },
        { "id": "cave_rat", "amount": 1 }
    ],
    "objectives": [
        { "type": "KILL", "target": "rat", "amount": 20 },
        { "type": "KILL", "target": "cave_rat", "amount": 5 }
    ],
    "rewards": [
        { "type": "ITEM", "id": "coin_copper", "amount": 30 }
    ]
}
```

### Fields

- `level` – position in the world. Must be **unique and sequential from 1**;
  it is stored in player saves, so reordering stages moves characters.
- `creatures` – what spawns in each combat room of the stage (`id` of a
  creature and how many).
- `objectives` – `type` is currently only `KILL`; `target` is a creature id
  that should be one of the stage's creatures. The stage is complete when
  every objective reaches `amount`.
- `rewards` – `type` is currently only `ITEM`; `id` is an item id or a
  currency (`coin_copper`, ...). Granted when the character moves to the next
  stage.

## Editing tips

- Add the stage path to `world.json`.
- A stage that references an unknown creature is skipped (logged at boot),
  which leaves a gap in the levels and blocks progression there.
