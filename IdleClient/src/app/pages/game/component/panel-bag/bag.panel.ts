import { Component, Input } from "@angular/core";

import { Character, EquipmentKey, Item } from "../../../../model";

import { CharacterEquipmentPanel } from "../panel-character-equipment/character-equipment.panel";
import { CharacterInventoryPanel } from "../panel-character-inventory/character-inventory.panel";
import { ItemDetailPanel } from "../panel-item-detail/item-detail.panel";

type BagSelection = {
    itemId: string;
    slot: string;
};

/**
 * The bag screen in three columns: the bag lists, the equipment with the belt, and the details of the picked item.
 * The pick is a bag item or an equipment slot, kept by id so it follows the character as the server updates it.
 */
@Component({
    selector: "app-bag-panel",
    templateUrl: "./bag.panel.html",
    styleUrls: ["./bag.panel.scss"],
    imports: [
        CharacterEquipmentPanel,
        CharacterInventoryPanel,
        ItemDetailPanel,
    ],
})

export class BagPanel {
    @Input() character!: Character;

    selection: BagSelection | null = null;

    get selectedSlot(): string {
        return this.selection?.slot ?? "";
    }

    get selectedBagItemId(): string {
        return this.selection && !this.selection.slot ? this.selection.itemId : "";
    }

    get selectedItem(): Item | null {
        if (!this.selection) {
            return null;
        }

        if (this.selection.slot) {
            return this.character.equipment[this.selection.slot.toLowerCase() as EquipmentKey] ?? null;
        }

        return this.character.inventory.items.find(item => item.id === this.selection!.itemId) ?? null;
    }

    pickSlot(slot: string): void {
        this.selection = { itemId: "", slot };
    }

    pickBagItem(item: Item): void {
        this.selection = { itemId: item.id, slot: "" };
    }

    clearSelection(): void {
        this.selection = null;
    }
}
