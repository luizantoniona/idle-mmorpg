/** Mirrors the server's `Domain::ActionType`, in the same order. */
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

/** Id of the only option of the idle action, the one that stops whatever is running. */
export const IDLE_OPTION_ID = "idle";

/** What an option produces: the item, with the name and the image id of its icon. */
export type ActionOptionItem = {
    id: string;
    name: string;
    icon: string;
};

/** `id` identifies the option inside its action; `minSkillLevel` is the level the character needs to run it. */
export type ActionOption = {
    id: string;
    minSkillLevel: number;
    duration: number;
    experience: number;
    description: string;
    item?: ActionOptionItem;
};

/** `skillLevel` is the character's level in the skill the action uses; options above it are locked. */
export type Action = {
    type: number;
    description: string;
    skillLevel: number;
    art?: string;
    options?: ActionOption[];
    selectedOption?: ActionOption;
};