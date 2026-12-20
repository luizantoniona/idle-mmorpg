import { HotspotType } from "./hub.model";

/** A price: `type` is `ITEM` (with the item `id`) or a currency type (`BASE`, `PREMIUM`), which has no `id`. */
export type HubCost = {
    type: string;
    id?: string;
    amount: number;
};

export type HubRequirement = {
    hub: string;
    hubName: string;
    stage: number;
    met: boolean;
};

export type WorldMapUnlock = {
    minLevel: number;
    cost: HubCost[];
    requires: HubRequirement[];
};

export type WorldMapHub = {
    id: string;
    name: string;
    description: string;
    x: number;
    y: number;
    current: boolean;
    adjacent: boolean;
    unlocked: boolean;
    /** Every stage the hub has today is done; a stage added later makes it `false` again. */
    completed: boolean;
    /** Hotspot types the hub has that are worth showing on the map (activities, barber, merchant). */
    features: HotspotType[];
    unlock?: WorldMapUnlock;
};

export type WorldMapLink = {
    from: string;
    to: string;
};

export type WorldMap = {
    width: number;
    height: number;
    hubs: WorldMapHub[];
    links: WorldMapLink[];
};
