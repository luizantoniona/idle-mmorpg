import { CharacterAppearance } from "../character/character-appearance.model";

export type AppearanceOption = {
    id: string;
    name: string;
    color?: string;
};

export type AppearanceCatalog = Record<keyof CharacterAppearance, AppearanceOption[]>;
