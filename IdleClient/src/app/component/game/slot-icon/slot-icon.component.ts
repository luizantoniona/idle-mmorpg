import { Component, Input } from "@angular/core";

const DEFAULT_ICON = "M5 5h14v14H5z";

const SLOT_ICONS: Record<string, string> = {
    HELMET: "M4 17v-3a8 8 0 0 1 16 0v3l-2 3h-3v-4H9v4H6zM12 3v4",
    ARMOR: "M8 3l4 2 4-2 5 4-2 4-3-1v11H8V10l-3 1-2-4zM12 5v6",
    LEG: "M7 3h10l1 18h-5l-1-12-1 12H6zM7 7h10",
    BOOT: "M6 4h6v7c0 1 .5 1.6 1.4 1.9l5.2 1.8c1.4.5 2.4 1.6 2.4 3.1V20H6zM6 7.5h6M6 17h15",
    WEAPON: "M20 4l-1 4-10 10-3-3L16 5zM6 13l5 5M7 17l-3 3",
    OFFHAND: "M12 3l8 3v6c0 5-4 8-8 9-4-1-8-4-8-9V6zM12 7v10M8 11h8",
    AMULET: "M5 3l7 11 7-11M12 14m-3 3a3 3 0 1 0 6 0a3 3 0 1 0-6 0",
    RING: "M12 16m-5.5 0a5.5 5.5 0 1 0 11 0a5.5 5.5 0 1 0-11 0M9.5 3h5l2.5 3-5 4-5-4z",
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
