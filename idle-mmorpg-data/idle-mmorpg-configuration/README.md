# ⚙️ idle-mmorpg-configuration

Global values read by the server at startup. Changing them requires a restart.

## Structure

- `configuration.json` – the settings object.
- `logo/` – the logo served to clients at `/image/logo.png`.

## Schema

```json
{
    "server": {
        "tickRate": 20,
        "logo": "logo/logo.png"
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
        }
    }
}
```

### Fields

- `server.tickRate` – world updates per second. Content is written in seconds,
  so changing this does not change the game pace.
- `server.logo` – logo path relative to this folder.
- `rates.progression.baseExperience` / `growthRate` – character level curve.
- `rates.levelUp` – maximum health, mana and stamina gained per level.

Balancing numbers that are still hardcoded in the server (such as vitals
regeneration) are meant to move here.
