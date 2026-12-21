# ⚡ Action

Activities a character can perform while idle.

## Structure

- `actions.json` – `{ "actions": [ "actions/train", ... ] }`.
- `actions/*.json` – one file per action.

## Action schema

```json
{
    "id": "TRAIN",
    "description": "Train your combat skills"
}
```

### Fields

- `id` – one of `IDLE`, `TRAIN`, `MINING`, `WOODCUTTING`, `FISHING`,
  `HERBALISM`. A new action needs server code.
- `description` – shown in the client.
- `art` *(optional)* – file name of the banner of the action's screen, in `art/` of this
  folder (`mining.svg`, about `480 x 180`). The server publishes it as the image
  `action-<name>` and sends it in the `art` field of the action. A hotspot can replace it with
  its own `screenArt` (see `World/README.md`).

## Options live in the hub

An action only exists in a hub that lists it in its `hub.json` (see
`World/README.md`). Each hub declares the options it offers:

```json
"actions": [
    {
        "id": "MINING",
        "options": [
            { "minSkillLevel": 0, "duration": 5, "experience": 1, "item": "ore_copper", "description": "Mine copper ore" }
        ]
    }
]
```

- `minSkillLevel` – level the character needs to run the option. Gathering
  actions use the skill of the same name (`MINING`, `WOODCUTTING`, `FISHING`,
  `HERBALISM`); actions with no skill of their own (`TRAIN`) use the
  character level. It is also the option's identifier inside the
  action, so it must be unique per action. New characters start at level 0
  (skills too), so a hub where they can arrive from the start needs an option
  with `minSkillLevel` `0`; otherwise the action is hidden and its hotspot
  cannot be clicked.
- `duration` – **seconds** one cycle takes (decimals allowed).
- `experience` – experience granted per completed cycle.
- `item` *(optional)* – item id the action produces.
- `description`.

If the character travels somewhere that does not offer the running option,
the action stops.

## Current behaviour

- `TRAIN`: each cycle grants `experience` to the skills of the equipped
  weapon and off-hand.
- `MINING`, `WOODCUTTING`, `FISHING`, `HERBALISM`: each cycle gives one `item`
  and grants `experience` to the skill of the same name.

## Editing tips

- Add the action path to `actions.json`.
- `item` must be an existing item id; the server logs unknown ones at boot.
