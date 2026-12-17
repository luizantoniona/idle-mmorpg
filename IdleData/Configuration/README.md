# ⚙️ Configuration

Global values read by the server at startup. Changing them requires a restart.

## Structure

- `configuration.json` – the settings object.
- `logo/` – the logo served to clients at `/image/logo`, and the optional
  square icon served at `/image/icon` (browser tab icon). PNG, JPEG, GIF and
  SVG are supported; the content type follows the file extension.

## Schema

```json
{
    "server": {
        "tickRate": 20,
        "logo": "logo/logo.svg",
        "icon": "logo/icon.svg"
    },
    "rates": {
        "progression": {
            "baseExperience": 100,
            "growthRate": 1.05
        },
        "levelUp": {
            "health": 10,
            "mana": 10,
            "stamina": 10
        },
        "combat": {
            "restSeconds": 5
        }
    }
}
```

### Fields

- `server.tickRate` – world updates per second. Content is written in seconds,
  so changing this does not change the game pace.
- `server.logo` – logo path relative to this folder.
- `server.icon` – square emblem used as the browser tab icon, path relative to
  this folder; optional, defaults to `server.logo`.
- `rates.progression.baseExperience` / `growthRate` – character level curve.
- `rates.levelUp` – maximum health, mana and stamina gained per level.
- `rates.combat.restSeconds` – seconds a combat room waits after a round
  ends (vitals regenerate meanwhile) before it repeats or closes; optional,
  default `5`.

Balancing numbers that are still hardcoded in the server (such as vitals
regeneration) are meant to move here.
