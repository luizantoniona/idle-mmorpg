## 🧩 [`idle-mmorpg-data`](https://github.com/luizantoniona/idle-mmorpg/tree/main/idle-mmorpg-data)

This package stores all of the static JSON content consumed by the server at
startup. Data is split into modules; each has its own README with the exact
schema the server reads.

### ✅ Modules

- [🗡️ `idle-mmorpg-item`](./idle-mmorpg-item/README.md) – consumables,
  equipment, weapons, tools and materials.
- [🐾 `idle-mmorpg-creature`](./idle-mmorpg-creature/README.md) – creatures,
  their stats and loot.
- [🤺 `idle-mmorpg-skill`](./idle-mmorpg-skill/README.md) – skills and their
  experience curves.
- [🔮 `idle-mmorpg-spell`](./idle-mmorpg-spell/README.md) – spells (not wired
  into gameplay yet).
- [⚡ `idle-mmorpg-action`](./idle-mmorpg-action/README.md) – idle activities
  and their options.
- [🗺️ `idle-mmorpg-world`](./idle-mmorpg-world/README.md) – stages, creatures,
  objectives and rewards.
- [⚙️ `idle-mmorpg-configuration`](./idle-mmorpg-configuration/README.md) –
  global tuning parameters and the logo.

### 📏 Conventions

- **Index files.** Every module has an index (`items.json`, `creatures.json`,
  `skills.json`, `spells.json`, `actions.json`, `world.json`). A file that is
  not listed in its index is not loaded.
- **Ids are stable.** `id` values are stored in player saves; renaming one
  breaks existing characters.
- **Time is in seconds.** `duration`, `cooldown` and `speed` are written in
  seconds (decimals allowed). The server converts to ticks when it needs to.
- **Icons live next to their JSON** and are referenced by file name. The file
  name is the image key served at `/image/{name}`, so it must be unique across
  all modules.
- **Enum-backed fields** (item `type`/`category`, skill and action `id`,
  milestone `type`) must match a value known to the server. A new value needs
  server code before it can be used in data.
- **Currencies** (`coin_copper`, `coin_silver`, `coin_gold`) are handled by the
  server and have no item file; they can be used in loot and rewards.
- **Load order matters for references**: items, creatures, skills, spells,
  actions, then the world.

### 🔎 Startup validation

At boot the server logs (to stderr) content problems it can detect:

- a stage that references an unknown creature is **skipped**;
- a stage with an invalid `level`, or stage levels inside a hub that are not
  sequential from 1 and unique;
- a hub whose `id` does not match its folder, that has no stages, or whose
  `unlock` has a level below 1 or an invalid cost;
- a route to a hub that does not exist, or a hub that cannot be reached from
  the starting hub;
- a `KILL` objective whose target is not one of the stage's creatures;
- loot, rewards or action items that do not exist;
- images that cannot be read.

Watch the server output after editing data.

### 🛠️ General editing tips

- Update the corresponding index file when adding or removing an entry.
- Paths in indexes are relative to their module and written without `.json`.
- Mind commas and value types; the parser does little validation.
