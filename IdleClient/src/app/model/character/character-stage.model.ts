export type CharacterStageObjective = {
    type: string;
    target: string;
    targetName: string;
    stageAmount: number;
    currentAmount: number;
};

export type CharacterStage = {
    stageLevel: number;
    completed: boolean;
    objectives: CharacterStageObjective[];
}; 