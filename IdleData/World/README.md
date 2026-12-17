# 🗺️ World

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
    "scene": {
        "background": "backgrounds/main_city.svg",
        "hero": { "x": 400, "y": 698 },
        "hotspots": [
            { "id": "mine", "label": "Copper Mine", "caption": "Mine", "x": 1165, "y": 656, "tone": "action", "action": "MINING", "art": "buildings/copper_mine.svg", "scale": 1 },
            { "id": "arena", "label": "Arena Gate", "caption": "Combat", "x": 650, "y": 656, "tone": "danger", "screen": "combat", "art": "buildings/arena_gate.svg" }
        ]
    },
    "actions": [
        {
            "id": "MINING",
            "options": [
                { "minSkillLevel": 0, "duration": 5, "experience": 1, "item": "ore_copper", "description": "Mine copper ore" }
            ]
        }
    ],
    "stages": [ "stages/1", "stages/2" ]
}
```

- `id` – stable identifier (it will be stored in player saves).
- `name`, `description` – presentation.
- `scene.hotspots` – the clickable points drawn over the hub scene. Each has an
  `id` (unique in the hub), `label`, `caption`, a position `x`/`y` in the
  scene's 1280 x 900 drawing, an optional `tone` (`action` by default, or
  `danger`) and **exactly one** of `action` (an action `id`, such as `MINING`;
  the point only appears while the character has that action) or `screen`
  (`hero`, `bag`, `map` or `combat`). A hub should have one `screen: "combat"`
  hotspot, since it is the only way to open the combat screen. A hub without
  `scene` has no hotspots.
- `scene.background` – optional SVG under `art/backgrounds/<name>.svg`.
- `scene.hero` – optional `x`/`y` where the hero's feet stand (default
  `400, 698`).
- Hotspot `art` – optional SVG under `art/buildings/<name>.svg`, and `scale`
  (default `1`, from `0.25` to `4`). With `art`, `x`/`y` is the
  **bottom-center** of the building; without it, the center of the marker.
  The building is drawn with the `width` x `height` of the SVG root, times
  `scale`, so the root needs `width`, `height` and `viewBox`.

### Hub art

Art files live in the shared library `art/` (one file can serve many hubs).
Names are `snake_case` (`a-z`, `0-9`, `_`) with the `.svg` extension; the
server publishes them as images `bg-<name>` and `bld-<name>`. An invalid art
is dropped and the hub loads without it (logged at boot): missing file, not an
`.svg`, `<script`, `<foreignObject`, `data:` or an external `href`, `scale` out
of range, `x`/`y` outside `0..1280` x `0..900`. It only warns about a root
without `width`/`height`/`viewBox`, `<text` or `<image`, and about size above
the budget (background 60 KB, building 8 KB, whole hub 120 KB).
- `actions` – the actions available in this hub and their options (schema in
  `Action/README.md`). A hub without `actions` offers none.
- `stages` – stage files of the hub, relative to the hub folder and written
  without `.json`.

### Unlock (optional)

A hub with an `unlock` must be unlocked once per character before it can be
visited. The first hub of `world.json` has none and is always available.

```json
"unlock": {
    "minLevel": 2,
    "cost": [ { "type": "ITEM", "id": "coin_copper", "amount": 20 } ]
}
```

- `minLevel` – character level required, at least 1.
- `cost` – `type` must be `ITEM`; `id` is an item id or a currency; the
  character pays it **once**, when unlocking. After that, travelling to the
  hub is free.

## Routes

`routes.json` lists which hubs are linked, in both directions. It is only
read when there is more than one hub:

```json
{ "routes": [ { "from": "main_city", "to": "outpost" } ] }
```

To unlock or travel to a hub, the character must be in a hub linked to it.
A hub with no route path from the starting hub is reported at boot. The
`outpost` hub in this repository is a **placeholder** used to exercise
routes and unlocks.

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
- `objectives` – the stage is complete when every objective reaches `amount`.
  - `KILL` – `target` is a creature id that should be one of the stage's
    creatures.
  - `COLLECT` – `target` is an item id. Progress follows the amount held in
    the inventory, and the items are **delivered** (removed) when the
    character moves to the next stage.
- `rewards` – `type` is currently only `ITEM`; `id` is an item id or a
  currency (`coin_copper`, ...). Granted when the character moves to the next
  stage.

## Editing tips

- Add the hub id to `world.json` and the stage paths to its `hub.json`.
- A hub whose `id` does not match its folder, or that has no stages, is not
  loaded; if no hub loads, the server cannot start the world.
- A stage that references an unknown creature is skipped (logged at boot),
  which leaves a gap in the levels and blocks progression there.
- Progress is stored per hub for every character.
