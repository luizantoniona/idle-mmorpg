export type CharacterCombat = {
    /** Attack from gear and the weapon skill, without the skill tree. */
    attack: number;
    /** Defense from gear, without the skill tree. */
    defense: number;
    /** Attack added by the skill tree nodes that are active with the equipped items. */
    attackBonus: number;
    defenseBonus: number;
    /** Seconds between two blows. */
    attackInterval: number;
    attackCounter: number;
    attackDuration: number;
    inCombat: boolean;
    autoRepeat: boolean;
};
