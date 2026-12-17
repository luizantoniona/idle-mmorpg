export type SkillNodeEffect = "ATTACK_BONUS" | "DEFENSE_BONUS" | "SPELL";

export type SkillBranch = {
    id: string;
    name: string;
};

export type SkillNodeRequirement = {
    node: string;
    rank: number;
};

export type SkillNode = {
    id: string;
    branch: string;
    name: string;
    description: string;
    effect: SkillNodeEffect;
    minSkillLevel: number;
    maxRank: number;
    cost: number;
    requires: SkillNodeRequirement[];
    spell?: string;
    valuePerRank?: number;
};

export type SkillTree = {
    branches: SkillBranch[];
    nodes: SkillNode[];
};

export type CharacterSkillTree = {
    skill: string;
    level: number;
    points: number;
    ranks: Record<string, number>;
    tree: SkillTree;
};
