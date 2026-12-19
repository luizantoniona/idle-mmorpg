export type CharacterAppearance = {
    body: string;
    skinTone: string;
    face: string;
    ears: string;
    nose: string;
    eyes: string;
    eyeColor: string;
    mouth: string;
    hair: string;
    hairColor: string;
    beard: string;
};

export type AppearanceField = keyof CharacterAppearance;
