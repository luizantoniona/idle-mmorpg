import { CreatureArt } from "./creature-art.model";
import { CreatureCombat } from "./creature-combat.model";
import { CreatureVitals } from "./creature-vitals.model";

export type Creature = {
    name: string;
    id: number;
    size: string;
    art: CreatureArt;
    combat: CreatureCombat;
    vitals: CreatureVitals;
};
