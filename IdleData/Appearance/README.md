## 🎨 [`Appearance`](https://github.com/luizantoniona/idle-mmorpg/tree/main/IdleData/Appearance)

The catalog of what a player can choose for a character, and the art that draws
it. A character stores only the **ids** picked here; the server rejects any id
that is not in the catalog (and never accepts a free color).

### Folder layout

```
Appearance/
├── appearance.json
├── body/    slim_legs.svg, slim_torso.svg, slim_arms.svg, sturdy_*.svg
├── face/    ears/    nose/    eyes/    mouth/
├── hair/    short_front.svg, long_back.svg, long_front.svg, ...
└── beard/
```

### `appearance.json`

One object with eleven fields, each a list of options, plus `salonFields`:

```json
{
    "salonFields": [ "hair", "hairColor", "beard" ],
    "body": [ { "id": "slim", "name": "Slim", "layers": { "legs": "body/slim_legs.svg", "torso": "body/slim_torso.svg", "arms": "body/slim_arms.svg" } } ],
    "skinTone": [ { "id": "fair", "name": "Fair", "color": "#f3d9c2" } ],
    "hair": [ { "id": "short", "name": "Short", "layers": { "front": "hair/short_front.svg" } }, { "id": "bald", "name": "Bald" } ]
}
```

| Field       | Kind    | Layers                          | Meaning                                    |
| ----------- | ------- | ------------------------------- | ------------------------------------------ |
| `body`      | shape   | `legs`, `torso`, `arms` (all)   | Torso, arms and legs, with a base outfit   |
| `skinTone`  | palette | —                               | Skin color                                 |
| `face`      | shape   | `face`                          | Face shape                                 |
| `ears`      | shape   | `ears`                          | Ears                                       |
| `nose`      | shape   | `nose`                          | Nose                                       |
| `eyes`      | shape   | `eyes`                          | Eyes and eyebrows                          |
| `eyeColor`  | palette | —                               | Iris color                                 |
| `mouth`     | shape   | `mouth`                         | Mouth                                      |
| `hair`      | shape   | `back`, `front` (any of them)   | Hairstyle; `bald` has no layers            |
| `hairColor` | palette | —                               | Hair, eyebrow and beard color              |
| `beard`     | shape   | `beard` (optional)              | Beard; `none` has no layers                |

- A **palette** option has a `color` (`#rrggbb`) and no `layers`.
- A **shape** option has `layers`: layer name → path of an SVG, relative to this
  folder. Every layer of the field is required, except on `hair` and `beard`,
  where an option may have any subset (including none).
- **The first option of each field is the default**, used when a request leaves
  the field out.
- `salonFields` lists the fields the salon can change after creation (the others
  are fixed when the character is created).
- **Ids are stable**: they are stored in player saves.
- The fields themselves are fixed in the server; a new field needs server and
  client code.

### Layer art

Every layer SVG uses the same `viewBox="-60 -160 120 160"`: the feet of the
character are at the origin, `y` grows downwards (the head is around `y = -125`).
The client stacks the layers in this order: `hair.back`, `body.legs`,
`body.torso`, `body.arms`, `ears`, `face`, `nose`, `eyes`, `mouth`, `beard`,
`hair.front`.

The server sends the SVG untouched, but the client keeps only drawing elements
(`g`, `path`, `circle`, `ellipse`, `rect`, `line`, `polygon`, `polyline`) and
presentation attributes. To make a shape follow a palette, add `data-fill` or
`data-stroke` next to the normal attribute (which stays as the fallback color):

| Value                    | Takes                                         |
| ------------------------ | --------------------------------------------- |
| `skin`, `skin-shade`     | The `skinTone` color, and a darker tone of it |
| `hair`, `hair-shade`     | The `hairColor` color, and a darker tone of it |
| `eye`                    | The `eyeColor` color                          |

### Startup validation

The server logs (to stderr) a field that is missing or empty, a duplicate `id`,
an option without `id` or `name`, a palette option without a valid `#rrggbb`
`color` or with `layers`, a shape option with an unknown or missing layer or an
SVG that cannot be read, and a `salonFields` entry that is not a field. Invalid
options are skipped.
