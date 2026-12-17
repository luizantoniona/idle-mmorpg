# 🔮 Spell

Spell definitions. A character can cast a spell it knows during a combat round
(`CHARACTER_CAST_SPELL`); the rest of the magic system (learning spells, magic
skills, elements) is still being designed.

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
    "skill": "INVOCATION",
    "manaCost": 10,
    "cooldown": 5,
    "effect": { "type": "damage", "value": 10 }
}
```

### Fields

- `type` – free text for now (`attack`, `heal`); only the `effect` decides what
  the spell does.
- `skill` – the skill line the spell belongs to (`INVOCATION`, `RESTORATION`,
  ...). Required: a spell with an unknown skill is not loaded.
  A character learns the spell by buying its node in that skill's tree (a node
  with `effect.type` `SPELL`, see `Skill/README.md`); a spell that is in no
  tree cannot be learned. Casting grants experience in that skill, like a
  weapon hit does.
  Casting also needs an equipped item (weapon or offhand slot) whose category
  has the same `skill`. It can be any kind of item (spellbook, staff, wand...):
  what counts is the category's `skill`, not the item type.
- `manaCost` – mana paid when the cast succeeds; this field will change with
  the magic design.
- `cooldown` – seconds.
- `effect.type` – `damage` (hits the first living creature) or `heal`
  (restores the caster's health); any other value makes the spell uncastable.
- `effect.value` – amount of damage or healing.
