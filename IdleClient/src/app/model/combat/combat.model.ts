import { Character } from "../character/character.model";
import { Creature } from "../creature/creature.model";

export type CombatState = 'WAITING' | 'RUNNING' | 'FINISHED';

export type Combat = {
    state: CombatState;
    result: string;
    characters: (Character & { ready: boolean })[];
    creatures: Creature[];
};
