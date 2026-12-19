import { AppearanceField } from "../character/character-appearance.model";

export type AppearanceOption = {
    id: string;
    name: string;
    color?: string;
    layers?: Record<string, string>;
};

export type AppearanceCatalog = {
    options: Record<AppearanceField, AppearanceOption[]>;
    salonFields: AppearanceField[];
};
