/** A timed regeneration (food, for now): it restores `health`, `mana` and `stamina` every second until `counter` reaches `duration` (both in ticks). It never changes the maximums. */
export type CharacterEffect = {
    source: string;
    sourceName: string;
    health: number;
    mana: number;
    stamina: number;
    duration: number;
    counter: number;
};
