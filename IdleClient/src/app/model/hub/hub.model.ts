import type { MerchantStockEntry } from "./merchant-stock.model";

/** Mirrors the server's `Domain::HotspotType`: what the hotspot does or which window it opens. */
export const HotspotType = {
    TRAIN: "TRAIN",
    MINING: "MINING",
    WOODCUTTING: "WOODCUTTING",
    FISHING: "FISHING",
    HERBALISM: "HERBALISM",
    COMBAT: "COMBAT",
    MAP: "MAP",
    HERO: "HERO",
    BAG: "BAG",
    SALON: "SALON",
    MERCHANT: "MERCHANT",
} as const;

export type HotspotType = typeof HotspotType[keyof typeof HotspotType];

export type HubHotspot = {
    id: string;
    type: HotspotType;
    label: string;
    caption: string;
    x: number;
    y: number;
    tone: "action" | "danger";
    actionType?: number;
    screen?: string;
    art?: string;
    scale?: number;
    stock?: MerchantStockEntry[];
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
