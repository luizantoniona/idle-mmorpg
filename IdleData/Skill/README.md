# 🤺 Skill

Skills a character levels up by using them.

## Structure

- `skills.json` – `{ "skills": [ "gathering/mining", ... ] }`.
- Folders group skills by category: `gathering/` and `vitals/`.
- Skills tied to an item type (weapon, shield and magic **masteries**) are not
  here: they are declared by their item type, see `Item/README.md`. The schema
  below applies to both.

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

- `id` – must match a skill known to the server (`MINING`, `VITALITY`,
  `SWORD_MASTERY`, ...). A new skill needs server code: skills are fixed, only
  their numbers and trees are data.
- `category`, `name`, `description`.
- `experience.base` / `experience.growth` – experience curve per level.
- `milestone` – optional reward every `interval` levels: `type` is one of
  `VITAL_HEALTH`, `VITAL_MANA`, `VITAL_STAMINA`, and `value` is added to that
  vital's maximum. Use `{}` for none.

## Skill tree (optional)

A skill may have a `tree`: every level of the skill gives the character one
point to spend on nodes of **that skill's own tree**. Branches only group nodes
(Sword offense, Sword defense...); they do not exclude each other, and there is
no respec yet. A node can be bought several times (ranks).

```json
"tree": {
    "branches": [ { "id": "offense", "name": "Offense" } ],
    "nodes": [
        {
            "id": "sharp_edge", "branch": "offense", "name": "Sharp Edge",
            "description": "Your sword bites deeper.",
            "minSkillLevel": 1, "maxRank": 5, "cost": 1,
            "requires": [ { "node": "other_node", "rank": 2 } ],
            "effect": { "type": "ATTACK_BONUS", "perRank": 0.2 }
        }
    ]
}
```

- `branch` – an id declared in `branches`.
- `minSkillLevel` – skill level needed to buy the node (default 0).
- `maxRank` – how many times it can be bought (default 1).
- `cost` – points per rank (default 1).
- `requires` – nodes that must already have at least that `rank`. A node can
  only require nodes **declared before it**, which rules out cycles.
- `effect.type` – `ATTACK_BONUS` or `DEFENSE_BONUS` (adds `perRank` times the
  bought rank) or `SPELL` (`spell` is a spell id, `maxRank` must be 1; the
  spell must be declared by the same item type, see `Item/README.md`). Only
  masteries have spells.

Bonus effects count only while an item of the mastery is equipped: the weapon
of that mastery (or no weapon for `FIST_MASTERY`), or an item of its type in the
weapon or offhand slot (see `Item/README.md`). Buying a `SPELL` node teaches the
spell, and the spell can only be cast with that node bought.

An invalid node is skipped and logged at boot. A spell that is in no skill tree
is reported too.

## Current behaviour

Weapon skills grow with combat and training, vitals skills grow when the
vital is spent or lost, and magic skills grow when a spell of that skill is
cast (see `Item/README.md`). Gathering skills grow with their action
(`MINING`, `WOODCUTTING`, `FISHING`, `HERBALISM`).
