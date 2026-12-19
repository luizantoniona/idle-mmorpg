## 🧩 [`IdleData`](https://github.com/luizantoniona/idle-mmorpg/tree/main/IdleData)

This package stores all of the static JSON content consumed by the server at
startup. Data is split into modules; each has its own README with the exact
schema the server reads.

### ✅ Modules

- [🎨 `Appearance`](./Appearance/README.md) – the character's look: eleven
  fields (body, skin, face, ears, nose, eyes, eye color, mouth, hair, hair
  color, beard), the SVG layers that draw them and what the salon can change.
- [🗡️ `Item`](./Item/README.md) – item types: each holds its items, and, for
  weapons, shields and tomes, the mastery (skill line, tree) and the spells.
- [🐾 `Creature`](./Creature/README.md) – creatures,
  their stats and loot.
- [🤺 `Skill`](./Skill/README.md) – gathering and vitals skills, their
  experience curves and the skill tree format.
- [⚡ `Action`](./Action/README.md) – idle activities
  and their options.
- [🗺️ `World`](./World/README.md) – stages, creatures,
  objectives and rewards.
- [⚙️ `Configuration`](./Configuration/README.md) –
  global tuning parameters and the logo.

### 📏 Conventions

- **Index files.** Every module has an index (`appearance.json` is the catalog
  itself, `items.json`, `creatures.json`,
  `skills.json`, `actions.json`, `world.json`). A file that is not listed in
  its index is not loaded.
- **Ids are stable.** `id` values are stored in player saves; renaming one
  breaks existing characters.
- **Time is in seconds.** `duration`, `cooldown` and `speed` are written in
  seconds (decimals allowed). The server converts to ticks when it needs to.
- **Icons live next to their JSON** and are referenced by file name. The file
  name is the image key served at `/image/{name}`, so it must be unique across
  all modules.
- **Enum-backed fields** (skill and mastery `id`, action `id`, hotspot `type`,
  milestone `type`) must match a value known to the server. A new value needs
  server code before it can be used in data. Item types are data.
- **Currencies** are listed in `Configuration/configuration.json` (`economy.currencies`:
  `type`, `name`, `symbol`, `icon`) and have no item file. A currency is written
  only with its `type` and an amount in loot, rewards and costs (`{ "type":
  "CURRENCY_BASE", "amount": 5 }`), never as an item id. Exactly one has type
  `CURRENCY_BASE`, the currency an item `price` is written in; the other type is
  `CURRENCY_PREMIUM`. There is no conversion between
  currencies.
- **Load order matters for references**: items (which also declare masteries
  and spells), creatures, skills, actions, then the world.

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
- an appearance option with a missing or unknown layer, a palette color that is
  not `#rrggbb`, or a `salonFields` entry that is not a field;
- images that cannot be read.

Watch the server output after editing data.

### 🛠️ General editing tips

- Update the corresponding index file when adding or removing an entry.
- Paths in indexes are relative to their module and written without `.json`.
- Mind commas and value types; the parser does little validation.
