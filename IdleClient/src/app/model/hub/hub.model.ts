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

/** Screens of the activity hotspots, one for each kind of action. */
export type ActivityScreen = "training" | "mining" | "woodcutting" | "fishing" | "herbalism";

/** Screens a hotspot can open, as sent by the server in `screen`. */
export type HotspotScreen = ActivityScreen | "combat" | "map" | "hero" | "bag" | "salon" | "shop";

type HubHotspotBase = {
    id: string;
    label: string;
    caption: string;
    x: number;
    y: number;
    tone: "action" | "danger";
    art?: string;
    scale?: number;
    screenArt?: string;
};

/** Opens the screen of an action of the hub (`ActivityHotspot` on the server). */
export type ActivityHotspot = HubHotspotBase & {
    type: typeof HotspotType.TRAIN | typeof HotspotType.MINING | typeof HotspotType.WOODCUTTING | typeof HotspotType.FISHING | typeof HotspotType.HERBALISM;
    actionType: number;
    screen: ActivityScreen;
};

/** Opens a fixed screen (`ScreenHotspot` on the server). */
export type ScreenHotspot = HubHotspotBase & {
    type: typeof HotspotType.COMBAT | typeof HotspotType.MAP | typeof HotspotType.HERO | typeof HotspotType.BAG;
    screen: HotspotScreen;
};

/** Opens the appearance editor (`SalonHotspot` on the server). */
export type SalonHotspot = HubHotspotBase & {
    type: typeof HotspotType.SALON;
    screen: "salon";
};

/** Opens a shop (`MerchantHotspot` on the server). */
export type MerchantHotspot = HubHotspotBase & {
    type: typeof HotspotType.MERCHANT;
    screen: "shop";
};

export type HubHotspot = ActivityHotspot | ScreenHotspot | SalonHotspot | MerchantHotspot;

/** The action type a hotspot starts, or `null` for the hotspots that open a screen. */
export function actionTypeOf(hotspot: HubHotspot): number | null {
    switch (hotspot.type) {
        case HotspotType.TRAIN:
        case HotspotType.MINING:
        case HotspotType.WOODCUTTING:
        case HotspotType.FISHING:
        case HotspotType.HERBALISM:
            return hotspot.actionType;
        default:
            return null;
    }
}

export type HubSceneLayer = {
    image: string;
    parallax: number;
    front: boolean;
};

export type HubScene = {
    layers?: HubSceneLayer[];
    hero?: { x: number; y: number };
};

export type Hub = {
    id: string;
    name: string;
    description: string;
    scene?: HubScene;
    hotspots: HubHotspot[];
};
