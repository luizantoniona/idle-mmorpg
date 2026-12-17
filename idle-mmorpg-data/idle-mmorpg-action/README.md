# ⚡ idle-mmorpg-action

Activities a character can perform while idle.

## Structure

- `actions.json` – `{ "actions": [ "actions/train", ... ] }`.
- `actions/*.json` – one file per action.

## Action schema

```json
{
    "id": "TRAIN",
    "description": "Train your combat skills",
    "options": [
        { "stage": 1, "duration": 2, "experience": 1, "description": "Initial training" },
        { "stage": 5, "duration": 2, "experience": 2, "description": "Advanced training" }
    ]
}
```

### Fields

- `id` – one of `IDLE`, `TRAIN`, `MINING`. A new action needs server code.
- `description` – shown in the client.
- `options` – progression tiers:
  - `stage` – minimum stage level that unlocks the option.
  - `duration` – **seconds** one cycle takes (decimals allowed).
  - `experience` – experience granted per completed cycle.
  - `item` *(optional)* – item id the action produces.
  - `description`.

## Current behaviour

Only `TRAIN` has an effect today: each cycle grants `experience` to the skills
of the equipped weapon and off-hand. `MINING` is selectable but does not
produce anything yet, and its `copper_ore` item does not exist.

## Editing tips

- Add the action path to `actions.json`.
- `item` must be an existing item id; the server logs unknown ones at boot.
