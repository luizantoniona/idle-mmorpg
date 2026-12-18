import { HotspotType } from "../../../../model";

export type ActivityIcon = {
    label: string;
    path: string;
};

/** Icon (stroke in a 24x24 box) and label of each hotspot type that the map shows over a location. */
export const ACTIVITY_ICONS: Partial<Record<HotspotType, ActivityIcon>> = {
    [HotspotType.TRAIN]: { label: "Training", path: "M5 19 L17 7 M14 4 L20 4 L20 10 M4 16 L8 20" },
    [HotspotType.MINING]: { label: "Mining", path: "M5 19 L15 9 M8 6 Q14 3 20 9 M8 6 L11 9" },
    [HotspotType.WOODCUTTING]: { label: "Woodcutting", path: "M6 20 L16 6 M12 4 L20 8 L16 12 Z" },
    [HotspotType.FISHING]: { label: "Fishing", path: "M3 12 Q9 4 16 10 L21 6 L20 12 L21 18 L16 14 Q9 20 3 12 Z" },
    [HotspotType.HERBALISM]: { label: "Herbalism", path: "M12 21 V10 M12 14 Q4 12 5 5 Q12 5 12 14 M12 12 Q19 10 19 4 Q12 4 12 12" },
    [HotspotType.COMBAT]: { label: "Combat", path: "M5 5 L19 19 M19 5 L5 19" },
};

export const LOCK_ICON_PATH = "M7 11 V8 Q7 3 12 3 Q17 3 17 8 V11 M5 11 H19 V21 H5 Z";
