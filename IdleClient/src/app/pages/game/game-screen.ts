export type GameScreen = "hero" | "bag" | "map" | "combat" | "salon" | "shop";

export type DockScreen = {
    id: GameScreen;
    label: string;
    icon: string;
};

export const DOCK_SCREENS: DockScreen[] = [
    { id: "hero", label: "Hero", icon: "M3 18c0-4 3-6 7-6s7 2 7 6M10 3a4 4 0 1 1 0 8a4 4 0 0 1 0-8z" },
    { id: "bag", label: "Bag", icon: "M5 7h10l1 11H4zM7 7V5a3 3 0 0 1 6 0v2" },
    { id: "map", label: "Map", icon: "M3 5l5-2 4 2 5-2v12l-5 2-4-2-5 2zM8 3v12M12 5v12" },
];

export const SCREEN_TITLES: Record<GameScreen, string> = {
    hero: "Hero & Skills",
    bag: "Equipment & Bag",
    map: "Beacon network",
    combat: "Arena Gate",
    salon: "Barber's Corner",
    shop: "General Store",
};
