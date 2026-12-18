/** Espelha `Domain::ActionType` do servidor, na mesma ordem. */
export const ActionType = {
    IDLE: 0,
    COMBAT: 1,
    TRAIN: 2,
    MINING: 3,
    WOODCUTTING: 4,
    FISHING: 5,
    HERBALISM: 6,
    UNKNOWN: 7,
} as const;

export type ActionOption = {
    minSkillLevel: number;
    duration: number;
    experience: number;
    item?: string;
};

export type Action = {
    type: number;
    description: string;
    options?: ActionOption[];
    selectedOption?: ActionOption;
};