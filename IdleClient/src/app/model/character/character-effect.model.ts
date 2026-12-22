/** A timed regeneration (food, for now): it restores `health`, `mana` and `stamina` every second until `remaining` runs out. It never changes the maximums. `duration` and `remaining` are in seconds, `remaining` as of the moment the server sent it. */
export type CharacterEffect = {
    source: string;
    sourceName: string;
    health: number;
    mana: number;
    stamina: number;
    duration: number;
    remaining: number;
};
