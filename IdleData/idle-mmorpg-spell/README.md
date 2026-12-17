# 🔮 idle-mmorpg-spell

Spell definitions. **Spells are not wired into gameplay yet**: they are loaded
and shown to the client, but casting does not exist and the magic system is
still being designed.

## Structure

- `spells.json` – `{ "spells": [ "spells/lightning_bolt", ... ] }`.
- `spells/*.json` – one file per spell, next to its icon.

## Spell schema

```json
{
    "id": "lightning_bolt",
    "name": "Lightning Bolt",
    "description": "Strikes the target with a bolt of lightning.",
    "icon": "lightning_bolt.gif",
    "type": "attack",
    "manaCost": 10,
    "cooldown": 5,
    "effect": { "type": "damage", "value": 10 }
}
```

### Fields

- `type` – free text for now (`attack`, `heal`).
- `manaCost` – resource cost; this field will change with the magic design.
- `cooldown` – seconds.
- `effect.type`, `effect.value`.
