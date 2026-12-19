import { Component, Input } from "@angular/core";
import { CommonModule } from "@angular/common";

import { PanelComponent } from "../../../../component/ui";

import { HeroFigureComponent, ItemComponent } from "../../../../component/game";

import { CharacterEquipPanel } from "./character-equip.panel";

import { Character } from "../../../../model";

@Component({
    selector: "app-character-equipment-panel",
    templateUrl: "./character-equipment.panel.html",
    styleUrls: ["./character-equipment.panel.scss"],
    imports: [
        CommonModule,
        PanelComponent,
        CharacterEquipPanel,
        HeroFigureComponent,
        ItemComponent,
    ],
})

export class CharacterEquipmentPanel {
    @Input() character!: Character;

    selectedSlot: string = "";

    showEquip = false;

    onSlotClick(slot: string) {
        this.selectedSlot = slot;
        this.showEquip = true;
    }

    onClose() {
        this.showEquip = false;
    }
}
