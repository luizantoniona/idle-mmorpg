export type Spell = {
    id: string;
    count: number;
    name: string;
    description: string;
    icon: string;
    type: string;
    skill: string;
    manaCost: number;
    /** Recharge in ticks; the spell is ready when `count` reaches it. Use `cooldownSeconds` to show time. */
    cooldown: number;
    cooldownSeconds: number;
};
