# 🤺 Skill

Skills a character levels up by using them.

## Structure

- `skills.json` – `{ "skills": [ "gathering/mining", ... ] }`.
- Folders group skills by category: `gathering/`, `magic/`, `vitals/`,
  `weapon/`.

## Skill schema

```json
{
    "id": "VITALITY",
    "name": "Vitality",
    "description": "Through rest and recovery, your body becomes more resilient.",
    "category": "vitals",
    "experience": { "base": 100, "growth": 1.05 },
    "milestone": { "interval": 1, "type": "VITAL_HEALTH", "value": 1 }
}
```

### Fields

- `id` – must match a skill known to the server (`MINING`, `SWORD_MASTERY`,
  `VITALITY`, ...). A new skill needs server code.
- `category`, `name`, `description`.
- `experience.base` / `experience.growth` – experience curve per level.
- `milestone` – optional reward every `interval` levels: `type` is one of
  `VITAL_HEALTH`, `VITAL_MANA`, `VITAL_STAMINA`, and `value` is added to that
  vital's maximum. Use `{}` for none.

## Current behaviour

Weapon skills grow with combat and training, vitals skills grow when the
vital is spent or lost, and magic skills grow when a spell of that skill is
cast (`skill` in the spell data, see `Spell/README.md`). Gathering skills exist
as data but nothing grants them experience yet.
