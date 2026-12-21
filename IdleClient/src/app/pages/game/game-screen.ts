import type { HotspotScreen } from "../../model";

export type GameScreen = HotspotScreen | "skills";

export type DockScreen = {
    id: GameScreen;
    label: string;
    icon: string;
};

export const DOCK_SCREENS: DockScreen[] = [
    { id: "hero", label: "Hero", icon: "M3 18c0-4 3-6 7-6s7 2 7 6M10 3a4 4 0 1 1 0 8a4 4 0 0 1 0-8z" },
    { id: "skills", label: "Skills", icon: "M10 2.5 L12.2 7.6 L17.7 8.1 L13.5 11.7 L14.8 17 L10 14.2 L5.2 17 L6.5 11.7 L2.3 8.1 L7.8 7.6 Z" },
    { id: "bag", label: "Bag", icon: "M5 7h10l1 11H4zM7 7V5a3 3 0 0 1 6 0v2" },
    { id: "map", label: "Map", icon: "M3 5l5-2 4 2 5-2v12l-5 2-4-2-5 2zM8 3v12M12 5v12" },
];

export const SCREEN_TITLES: Record<GameScreen, string> = {
    hero: "Hero",
    skills: "Skills",
    bag: "Equipment & Bag",
    map: "Beacon network",
    combat: "Arena Gate",
    salon: "Barber's Corner",
    shop: "General Store",
    training: "Training",
    mining: "Mining",
    woodcutting: "Woodcutting",
    fishing: "Fishing",
    herbalism: "Herbalism",
};
