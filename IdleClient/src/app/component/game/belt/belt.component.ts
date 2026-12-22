import { Component, EventEmitter, Input, Output } from "@angular/core";

import { ImageComponent } from "../../ui";

import { CharacterBelt, CharacterBeltSlot, Item } from "../../../model";

/**
 * Consumable belt: one button per slot with the icon, the amount left in the bag and a sweep while the slot recharges.
 * The slot size comes from the `--belt-slot-size` variable of the parent.
 */
@Component({
    selector: "app-belt",
    templateUrl: "./belt.component.html",
    styleUrls: ["./belt.component.scss"],
    imports: [
        ImageComponent,
    ],
})

export class BeltComponent {
    @Input() belt?: CharacterBelt;
    /** Items in the bag, used to show how many of each belt item are left. */
    @Input() items: Item[] = [];
    /** Emits the index of the clicked slot. */
    @Output() slotClick = new EventEmitter<number>();

    get slots(): CharacterBeltSlot[] {
        return this.belt?.slots ?? [];
    }

    amountOf(slot: CharacterBeltSlot): number {
        return this.items.find(item => item.id === slot.item)?.amount ?? 0;
    }

    isDepleted(slot: CharacterBeltSlot): boolean {
        return !!slot.item && this.amountOf(slot) === 0;
    }
}
