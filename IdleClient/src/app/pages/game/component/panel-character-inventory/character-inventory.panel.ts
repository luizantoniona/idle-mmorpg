import { Component, Input, OnChanges, inject } from "@angular/core";
import { CommonModule } from "@angular/common";

import { PanelComponent } from "../../../../component/ui";

import { ItemComponent } from "../../../../component/game";

import { Character } from "../../../../model";
import { Item } from "../../../../model";

import { WebsocketService } from "../../../../service";

/**
 * Bag in two panels: equipment (items whose category some slot accepts) and everything else
 * (consumables, ores, materials). The lists are computed when the character changes, not in
 * getters, so a new array is not returned on every change-detection pass.
 */
@Component({
    selector: "app-character-inventory-panel",
    templateUrl: "./character-inventory.panel.html",
    styleUrls: ["./character-inventory.panel.scss"],
    imports: [
        CommonModule,
        PanelComponent,
        ItemComponent,
    ],
})

export class CharacterInventoryPanel implements OnChanges {
    @Input() character!: Character;

    gear: Item[] = [];
    supplies: Item[] = [];

    private websocketService = inject(WebsocketService);

    ngOnChanges(): void {
        const items = this.character?.inventory?.items ?? [];
        const gearCategories = new Set((this.character?.equipment?.slots ?? []).flatMap(slot => slot.categories));

        this.gear = items.filter(item => gearCategories.has(item.category));
        this.supplies = items.filter(item => !gearCategories.has(item.category));
    }

    sendMessage(data: any): void {
        this.websocketService.send(data);
    }

    useItem(item: Item | null) {
        this.sendMessage({
            type: "CHARACTER_ITEM_USE",
            payload: {
                item: item ? item.id : ""
            }
        });
    }
}
