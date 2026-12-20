import { HotspotType } from "../../../../model";

export type FeatureIcon = {
    label: string;
    path: string;
};

/** Icon (stroke in a 24x24 box) and label of each hotspot type; the map shows on a location only the types that are features. */
export const FEATURE_ICONS: Record<HotspotType, FeatureIcon> = {
    [HotspotType.TRAIN]: { label: "Training", path: "M19 5 L9 15 M6.5 12.5 L11.5 17.5 M8.5 15.5 L5 19 M17 5 H19 V7" },
    [HotspotType.MINING]: { label: "Mining", path: "M4 20 L14 10 M7 6 Q14 2 20 9 M7 6 L10.5 9.5 M20 9 L16 9.5" },
    [HotspotType.WOODCUTTING]: { label: "Woodcutting", path: "M5 20 L14 9 M12 5 L20 8 L19 14 L14 11 Z" },
    [HotspotType.FISHING]: { label: "Fishing", path: "M3 12 Q9 5 16 10 Q18 11 21 8 L20 12 L21 16 Q18 13 16 14 Q9 19 3 12 Z M7 11.5 H7.1" },
    [HotspotType.HERBALISM]: { label: "Herbalism", path: "M12 21 V10 M12 14 Q4 12 5 5 Q12 5 12 14 M12 12 Q19 10 19 4 Q12 4 12 12" },
    [HotspotType.COMBAT]: { label: "Combat", path: "M5 5 L19 19 M19 5 L5 19 M4 9 L9 4 M20 9 L15 4" },
    [HotspotType.MAP]: { label: "Travel", path: "M12 3 V21 M6 5 H17 L20 8.5 L17 12 H6 Z M18 14 H7 L4 17.5 L7 21 H12" },
    [HotspotType.HERO]: { label: "Hero", path: "M4 20 Q4 14 12 14 Q20 14 20 20 M8 7 a4 4 0 1 0 8 0 a4 4 0 1 0 -8 0" },
    [HotspotType.BAG]: { label: "Bag", path: "M5 8 H19 L20 21 H4 Z M8 8 V6 A4 4 0 0 1 16 6 V8" },
    [HotspotType.SALON]: { label: "Barber", path: "M4 6 a3 3 0 1 0 6 0 a3 3 0 1 0 -6 0 M14 6 a3 3 0 1 0 6 0 a3 3 0 1 0 -6 0 M8.5 8.5 L18 21 M15.5 8.5 L6 21" },
    [HotspotType.MERCHANT]: { label: "Merchant", path: "M9 4 L12 7 L15 4 M8 8 H16 Q21 13 18.5 18 Q16.5 21 12 21 Q7.5 21 5.5 18 Q3 13 8 8 Z" },
};

export const LOCK_ICON_PATH = "M7 11 V8 Q7 3 12 3 Q17 3 17 8 V11 M5 11 H19 V21 H5 Z";
