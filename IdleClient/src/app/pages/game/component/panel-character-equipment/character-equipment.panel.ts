import { Component, EventEmitter, Input, Output, inject } from "@angular/core";

import { PanelComponent } from "../../../../component/ui";

import { BeltComponent, HeroFigureComponent, ItemComponent } from "../../../../component/game";

import { Character, Item } from "../../../../model";

import { WebsocketService } from "../../../../service";

/**
 * The paperdoll: one square per equipment slot around the character, with the belt between the weapon and the
 * offhand. Clicking a slot reports its id; clicking a belt slot empties it.
 */
@Component({
    selector: "app-character-equipment-panel",
    templateUrl: "./character-equipment.panel.html",
    styleUrls: ["./character-equipment.panel.scss"],
    imports: [
        BeltComponent,
        PanelComponent,
        HeroFigureComponent,
        ItemComponent,
    ],
})

export class CharacterEquipmentPanel {
    @Input() character!: Character;
    /** Id of the slot to draw as picked, or an empty string. */
    @Input() selectedSlot = "";

    @Output() slotSelected = new EventEmitter<string>();

    private websocketService = inject(WebsocketService);

    get bagItems(): Item[] {
        return this.character?.inventory?.items ?? [];
    }

    get beltSlots(): number {
        return this.character?.belt?.slots.length ?? 0;
    }

    clearBeltSlot(slot: number): void {
        this.websocketService.send({
            type: "CHARACTER_BELT_SET",
            payload: { slot, item: "" }
        });
    }
}
