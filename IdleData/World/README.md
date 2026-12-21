# 🗺️ World

The world is a set of **hubs** (cities). Each hub has its own ordered list of
stages. A character completes the objectives of a stage and moves to the next
one. A hub can be a whole town or a single place (a wood, a pond, a quarry);
hubs are linked by routes.

## Structure

- `world.json` – `{ "map": { "width": 1500, "height": 1500 }, "hubs": [ "dawnwick",
  "hollow_wood", ... ] }`. `map` is the size of the map plane (integers from 100
  to 10000; each world, later each region, sets its own) and bounds the hub `map`
  positions. Only the hubs listed here are loaded; a hub folder that is not
  listed stays on disk unused. The starting hub is `characters.start.hub` in
  `Configuration/configuration.json`.
- `hubs/<id>/hub.json` – one folder per hub; the folder name must be the hub
  `id`.
- `hubs/<id>/stages/<n>.json` – one file per stage of that hub.

## Hub schema

```json
{
    "id": "dawnwick",
    "name": "Dawnwick",
    "description": "A quiet village at the edge of the Great Beacon's light.",
    "map": { "x": 300, "y": 320 },
    "scene": {
        "layers": [
            { "file": "art/sky.svg", "parallax": 0.1 },
            { "file": "art/far.svg", "parallax": 0.25 },
            { "file": "art/mid.svg", "parallax": 0.5 },
            { "file": "art/ground.svg" },
            { "file": "art/front.svg", "parallax": -0.8, "front": true }
        ],
        "hero": { "x": 400, "y": 698 },
        "hotspots": [
            { "id": "training", "type": "TRAIN", "label": "Training Yard", "caption": "Train", "x": 213, "y": 656, "tone": "action", "art": "buildings/training_yard.svg", "scale": 1 },
            { "id": "barn", "type": "COMBAT", "label": "Barn Pit", "caption": "Combat", "x": 650, "y": 656, "tone": "danger", "art": "buildings/arena_gate.svg" }
        ]
    },
    "actions": [
        {
            "id": "TRAIN",
            "options": [
                { "id": "village_training", "minSkillLevel": 1, "duration": 2, "experience": 1, "description": "Village training" }
            ]
        }
    ],
    "stages": [ "stages/1", "stages/2" ]
}
```

- `id` – stable identifier (it will be stored in player saves).
- `name`, `description` – presentation.
- `map` – the position of the hub on the world map, integers `x` in
  `0..map.width` and `y` in `0..map.height` of `world.json`. Without it the hub is drawn in the center and the server
  logs it at boot.
- `scene.hotspots` – the clickable points drawn over the hub scene. Each has an
  `id` (unique in the hub), a `type` (see below), `label`, `caption`, a position
  `x`/`y` in the scene's 1280 x 900 drawing and an optional `tone` (`action` by
  default, or `danger`). A hub should have one `COMBAT` hotspot, since it is
  the only way to open the combat screen. A hub without `scene` has no
  hotspots.

### Hotspot types

The `type` says **what the hotspot does**; the art is free (a `MINING` hotspot
can be a copper mine in a village and a rock face at an outpost). Activity types
also show up as icons over the hub on the world map.

| Type | Kind | What it does |
| ---- | ---- | ------------ |
| `TRAIN` | activity | Starts the hub's `TRAIN` action. |
| `MINING` | activity | Starts the hub's `MINING` action. |
| `WOODCUTTING` | activity | Starts the hub's `WOODCUTTING` action. |
| `FISHING` | activity | Starts the hub's `FISHING` action. |
| `HERBALISM` | activity | Starts the hub's `HERBALISM` action. |
| `COMBAT` | screen | Opens the combat rooms screen. |
| `MAP` | screen | Opens the world map (travel). |
| `HERO` | screen | Opens the hero screen. |
| `BAG` | screen | Opens the bag screen. |
| `SALON` | screen | Opens the appearance editor (paid, see `economy.salon.editCost`). |
| `MERCHANT` | screen | Opens a shop. Needs `stock`: the ids of the items it sells (see below). |

A `MERCHANT` hotspot sells the items in its `stock`, always available, at the
item's `price` plus `economy.merchant.markupPercent` (rounded up), in the
`CURRENCY_BASE` currency. A stock id that does not exist, has no `price` or is
repeated is ignored (logged at boot). What the player pays goes to the hub's
treasury.

A merchant also **buys** items from players, for the item's `price`, but only
what it does not sell itself, and only while the treasury of the hub can pay the
whole amount. What it buys becomes extra stock of the hub, which every merchant
of that hub can sell back at the marked-up price.

An activity hotspot only appears while the character has that action, so the
hub must list the matching action in `actions`. A new type needs server code
(`HotspotType`, `HotspotHelper`).
- `scene.layers` – optional list (at most 8) of backdrop layers, drawn **back to front**.
  Each entry has `file` (SVG under the hub's own `art/<name>.svg`), `parallax` (optional,
  `-1` to `1`, default `0`) and `front` (optional, default `false`). A `front` layer is drawn
  over the buildings and the hero, the others behind them. `parallax` is how far the layer
  shifts with the pointer (up to 60 units at `1`): positive layers (sky, far hills) follow the
  pointer a little and feel distant, `0` stays put (put the ground the buildings stand on there,
  or they drift off their spot), negative layers (foreground grass) go against the pointer and
  feel close.
  A layer is placed **centered on the scene and aligned to its floor** (the bottom edge), so it
  may be wider than `1280`: the scene camera shows up to about 1700 units of width, more on
  ultrawide screens, so make backdrop layers `2000 x 900` and keep the middle `1280` as the
  playable area. A layer `1280` wide or less is mirrored to both sides instead (the old
  single-background behavior), which repeats its shapes. The old `scene.background` is no
  longer read (logged as obsolete).
- `scene.hero` – optional `x`/`y` where the hero's feet stand (default
  `400, 698`).
- Hotspot `art` – optional SVG, either shared (`buildings/<name>.svg`, in the world's
  `buildings/` folder, used by many hubs) or only for this hub (`art/<name>.svg`, in the
  hub's own folder), and `scale`
  (default `1`, from `0.25` to `4`). With `art`, `x`/`y` is the
  **bottom-center** of the building; without it, the center of the marker.
  The building is drawn with the `width` x `height` of the SVG root, times
  `scale`, so the root needs `width`, `height` and `viewBox`.
- Hotspot `screenArt` – optional banner (`art/<name>.svg`, in the hub's own folder, about
  `480 x 180`) shown at the top of the screen the hotspot opens. An activity hotspot (mine,
  woodcutting, fishing, herbalism, training) falls back to the art of its action (see
  `Action/README.md`); a merchant shows no banner without it. It is published as `bg-<hub>-<name>`
  and counts toward the hub budget.

### Hub art

Art lives in two places. **Backdrop layers** (and any building only that hub uses) sit in
the hub's own folder, `hubs/<hub>/art/`, next to its `hub.json` and `stages/`, so a hub is
self-contained. **Shared buildings** (one file serving many hubs, like the arena gate or the
signpost) sit in `buildings/` at the world root. A backdrop layer can only come from the hub's
own `art/`. Names are `snake_case` (`a-z`, `0-9`, `_`) with the `.svg` extension; the
server publishes them as images `bg-<hub>-<name>` (layer), `bld-<hub>-<name>` (hub's own
building) and `bld-<name>` (shared building). An invalid art
is dropped and the hub loads without it (logged at boot): missing file, not an
`.svg`, `<script`, `<foreignObject`, `data:` or an external `href`, `scale` out
of range, `x`/`y` outside `0..1280` x `0..900`. It only warns about a root
without `width`/`height`/`viewBox`, `<text` or `<image`, and about size above
the budget (each backdrop layer 60 KB, building 8 KB, whole hub 120 KB, layers included).
A parallax outside `-1..1` or an invalid layer entry is skipped.
- `actions` – the actions available in this hub and their options (schema in
  `Action/README.md`). A hub without `actions` offers none.
- `stages` – stage files of the hub, relative to the hub folder and written
  without `.json`.

### Unlock (optional)

A hub with an `unlock` must be unlocked once per character before it can be
visited. A hub without one is always available.

```json
"unlock": {
    "minLevel": 5,
    "requires": [ { "hub": "lantern_crossroads", "stage": 2 } ],
    "cost": [ { "type": "CURRENCY_BASE", "amount": 30 } ]
}
```

All three fields are optional and add up:

- `minLevel` – character level required, at least 1 (default 1).
- `requires` – stages the character must have **completed** in other hubs. A
  stage counts as completed when the character is past it or is on it with all
  objectives met. The hub and the stage must exist (checked at boot).
- `cost` – `type` must be `ITEM`; `id` is an item id or a currency; the
  character pays it **once**, when unlocking. After that, travelling to the
  hub is free.

The world map shows a hub that is unlocked, or linked to an unlocked hub
(discovered). Hubs further away stay hidden until a neighbour is unlocked.

## Routes

`routes.json` lists which hubs are linked, in both directions. It is only
read when there is more than one hub:

```json
{ "routes": [ { "from": "dawnwick", "to": "lantern_crossroads" } ] }
```

To unlock or travel to a hub, the character must be in a hub linked to it.
A hub with no route path from the starting hub is reported at boot. In this
repository the starting village `dawnwick` is linked to its gathering areas
and to `lantern_crossroads` (unlocked by finishing the village's stage 6),
which leads to `saltmere`.
## Stage schema

```json
{
    "level": 5,
    "creatures": [
        { "id": "field_rat", "amount": 3 },
        { "id": "carrion_crow", "amount": 1 }
    ],
    "objectives": [
        { "type": "KILL", "target": "field_rat", "amount": 20 },
        { "type": "KILL", "target": "carrion_crow", "amount": 5 }
    ],
    "rewards": [
        { "type": "CURRENCY_BASE", "amount": 30 }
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
- `rewards` – `type` is `ITEM` (then `id` is an item id) or a currency type
  such as `CURRENCY_BASE`, which needs only `amount`. Granted when the character moves
  to the next stage. An unlock `cost` has the same shape.

## Editing tips

- Add the hub id to `world.json` and the stage paths to its `hub.json`.
- A hub whose `id` does not match its folder, or that has no stages, is not
  loaded; if no hub loads, the server cannot start the world.
- A stage that references an unknown creature is skipped (logged at boot),
  which leaves a gap in the levels and blocks progression there.
- Progress is stored per hub for every character.
