export type HubCost = {
    id: string;
    amount: number;
};

export type HubRoute = {
    id: string;
    name: string;
    description: string;
    unlocked: boolean;
    minLevel: number;
    cost: HubCost[];
};
