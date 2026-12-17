# 🗺️ idle-mmorpg-world

The world is a set of **hubs** (cities). Each hub has its own ordered list of
stages. A character completes the objectives of a stage and moves to the next
one. Today there is a single hub; routes between hubs are still being
designed.

## Structure

- `world.json` – `{ "hubs": [ "main_city" ] }`. The first hub is the starting
  hub.
- `hubs/<id>/hub.json` – one folder per hub; the folder name must be the hub
  `id`.
- `hubs/<id>/stages/<n>.json` – one file per stage of that hub.

## Hub schema

```json
{
    "id": "main_city",
    "name": "Main City",
    "description": "The largest city left, kept alive by its beacon.",
    "stages": [ "stages/1", "stages/2" ]
}
```

- `id` – stable identifier (it will be stored in player saves).
- `name`, `description` – presentation.
- `stages` – stage files of the hub, relative to the hub folder and written
  without `.json`.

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

- `level` – position inside the hub. Must be **unique and sequential from
  1**; it is stored in player saves, so reordering stages moves characters.
- `creatures` – what spawns in each combat room of the stage (`id` of a
  creature and how many).
- `objectives` – `type` is currently only `KILL`; `target` is a creature id
  that should be one of the stage's creatures. The stage is complete when
  every objective reaches `amount`.
- `rewards` – `type` is currently only `ITEM`; `id` is an item id or a
  currency (`coin_copper`, ...). Granted when the character moves to the next
  stage.

## Editing tips

- Add the hub id to `world.json` and the stage paths to its `hub.json`.
- A hub whose `id` does not match its folder, or that has no stages, is not
  loaded; if no hub loads, the server cannot start the world.
- A stage that references an unknown creature is skipped (logged at boot),
  which leaves a gap in the levels and blocks progression there.
- Characters still use the starting hub only: per-hub progress, unlocks and
  routes are planned in `DESIGN.md`.
