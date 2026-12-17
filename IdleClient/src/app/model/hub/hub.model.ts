export type HubHotspot = {
    id: string;
    label: string;
    caption: string;
    x: number;
    y: number;
    tone: "action" | "danger";
    actionType?: number;
    screen?: string;
    art?: string;
    scale?: number;
};

export type HubScene = {
    background?: string;
    hero?: { x: number; y: number };
};

export type Hub = {
    id: string;
    name: string;
    description: string;
    scene?: HubScene;
    hotspots: HubHotspot[];
};
