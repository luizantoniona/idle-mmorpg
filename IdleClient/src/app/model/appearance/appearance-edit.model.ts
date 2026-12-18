import { CharacterAppearance } from "../character/character-appearance.model";
import { HubCost } from "../hub/world-map.model";

export type AppearanceEdit = {
    appearance: CharacterAppearance;
    editCost: HubCost;
};
