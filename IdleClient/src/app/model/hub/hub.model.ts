export type HubHotspot = {
    id: string;
    label: string;
    caption: string;
    x: number;
    y: number;
    tone: "action" | "danger";
    actionType?: number;
    screen?: string;
};

export type Hub = {
    id: string;
    name: string;
    description: string;
    hotspots: HubHotspot[];
};
