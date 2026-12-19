import { Component, Input } from "@angular/core";

const DEFAULT_ICON = "M5 5h14v14H5z";

const SLOT_ICONS: Record<string, string> = {
    HELMET: "M5 14a7 7 0 0 1 14 0v4H5zM9 14h6",
    ARMOR: "M7 4l5 2 5-2 3 4-3 3v9H7v-9L4 8z",
    LEG: "M7 4h10l1 16h-5l-1-9-1 9H6z",
    BOOT: "M8 4h6v9l5 3v4H6v-6z",
    WEAPON: "M6 18L19 5M4 14l6 6M4 20l2-2",
    OFFHAND: "M12 3l7 3v6c0 4-3 7-7 9-4-2-7-5-7-9V6z",
    AMULET: "M5 4c1 6 3 9 7 11M19 4c-1 6-3 9-7 11M12 15m-3 0a3 3 0 1 0 6 0a3 3 0 1 0-6 0",
    RING: "M12 15m-6 0a6 6 0 1 0 12 0a6 6 0 1 0-12 0M12 3l3 3-3 3-3-3z",
};

/** Silhouette of an equipment slot; it inherits the text color, so it follows the theme. */
@Component({
    selector: "app-slot-icon",
    templateUrl: "./slot-icon.component.html",
    styleUrls: ["./slot-icon.component.scss"],
})

export class SlotIconComponent {
    @Input() slot = "";

    get path(): string {
        return SLOT_ICONS[this.slot] ?? DEFAULT_ICON;
    }
}
