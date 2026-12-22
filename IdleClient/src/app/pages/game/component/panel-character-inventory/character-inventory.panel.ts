import { Component, EventEmitter, Input, OnChanges, Output } from "@angular/core";

import { PanelComponent } from "../../../../component/ui";

import { ItemComponent } from "../../../../component/game";

import { Character, Item } from "../../../../model";

/**
 * Bag in two panels: equipment (items whose category some slot accepts) and everything else
 * (consumables, ores, materials). The lists are computed when the character changes, not in
 * getters, so a new array is not returned on every change-detection pass. Clicking an item reports it;
 * what to do with it is decided in the detail panel.
 */
@Component({
    selector: "app-character-inventory-panel",
    templateUrl: "./character-inventory.panel.html",
    styleUrls: ["./character-inventory.panel.scss"],
    imports: [
        PanelComponent,
        ItemComponent,
    ],
})

export class CharacterInventoryPanel implements OnChanges {
    @Input() character!: Character;
    /** Id of the bag item to draw as picked, or an empty string. */
    @Input() selectedId = "";

    @Output() itemSelected = new EventEmitter<Item>();

    gear: Item[] = [];
    supplies: Item[] = [];

    ngOnChanges(): void {
        const items = this.character?.inventory?.items ?? [];
        const gearCategories = new Set((this.character?.equipment?.slots ?? []).flatMap(slot => slot.categories));

        this.gear = items.filter(item => gearCategories.has(item.category));
        this.supplies = items.filter(item => !gearCategories.has(item.category));
    }
}
