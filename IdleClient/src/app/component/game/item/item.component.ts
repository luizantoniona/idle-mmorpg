import { Component, EventEmitter, Input, Output } from "@angular/core";

import { ImageComponent, TooltipComponent } from "../../ui";

import { SlotIconComponent } from "../slot-icon/slot-icon.component";

import { Item } from "../../../model";

export type ItemMode = "inventory" | "slot";

/**
 * An item as a square: in `inventory` mode it shows the icon and the amount, in `slot` mode it is an equipment slot
 * (the icon of the slot while empty). It only reports the click; what to do with the item is up to the parent.
 */
@Component({
    selector: "app-item",
    templateUrl: "./item.component.html",
    styleUrls: ["./item.component.scss"],
    imports: [
        ImageComponent,
        SlotIconComponent,
        TooltipComponent,
    ],
})

export class ItemComponent {
    @Input() item!: Item;
    @Input() slot?: string;
    @Input() mode: ItemMode = "inventory";
    /** Draws the square as the one the player picked. */
    @Input() highlighted = false;

    @Output() selected = new EventEmitter<void>();
}
