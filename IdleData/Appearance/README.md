## 🎨 [`Appearance`](https://github.com/luizantoniona/idle-mmorpg/tree/main/IdleData/Appearance)

The catalog of what a player can choose when creating a character. A character
stores only the **ids** picked here; the server rejects any id that is not in
the catalog (and never accepts a free color).

### `appearance.json`

One object with four fields, each a list of options:

```json
{
    "body": [ { "id": "slim", "name": "Slim" } ],
    "skinTone": [ { "id": "fair", "name": "Fair", "color": "#f3d9c2" } ],
    "hair": [ { "id": "short", "name": "Short" } ],
    "hairColor": [ { "id": "black", "name": "Black", "color": "#1f1b1c" } ]
}
```

| Field       | Option keys              | Meaning                                  |
| ----------- | ------------------------ | ---------------------------------------- |
| `body`      | `id`, `name`             | Body shape (drawn by the client)         |
| `skinTone`  | `id`, `name`, `color`    | Palette entry; `color` is `#rrggbb`      |
| `hair`      | `id`, `name`             | Hairstyle (drawn by the client)          |
| `hairColor` | `id`, `name`, `color`    | Palette entry; `color` is `#rrggbb`      |

- **The first option of each field is the default**, used when a request leaves
  the field out.
- **Ids are stable**: they are stored in player saves. Removing or renaming one
  leaves existing characters with an id the client falls back from.
- A new `body` or `hair` option needs its art in the client before it is useful.
- The fields themselves (`body`, `skinTone`, `hair`, `hairColor`) are fixed in
  the server; a new field needs server and client code.

### Startup validation

The server logs (to stderr) a field that is missing or empty, a duplicate `id`,
an option without `id` or `name`, and a palette option without a valid `#rrggbb`
`color`. Invalid options are skipped.
