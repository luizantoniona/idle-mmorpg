import { Component, Input, inject, EventEmitter, Output } from "@angular/core";
import { CommonModule } from "@angular/common";

import { ButtonComponent, PopupComponent, TooltipComponent } from "../../../../component/ui";

import { ItemComponent, SlotIconComponent } from "../../../../component/game";

import { Character } from "../../../../model";
import { Item } from "../../../../model";

import { WebsocketService } from "../../../../service";

@Component({
    selector: "app-character-equip-panel",
    templateUrl: "./character-equip.panel.html",
    styleUrls: ["./character-equip.panel.scss"],
    imports: [
        CommonModule,
        ButtonComponent,
        PopupComponent,
        TooltipComponent,
        ItemComponent,
        SlotIconComponent,
    ],
})

export class CharacterEquipPanel {
    @Input() visible = false;
    @Input() character!: Character;
    @Input() slot: string = "";
    @Output() closed = new EventEmitter<void>();

    private websocketService = inject(WebsocketService);

    sendMessage(data: any): void {
        this.websocketService.send(data);
    }

    getSlotDefinition() {
        return this.character?.equipment?.slots?.find(slot => slot.id === this.slot);
    }

    getSlotName(): string {
        if (!this.slot) return "";

        const definition = this.getSlotDefinition();
        if (definition) return definition.name;

        const treated = this.slot
            .replace(/([a-z])([A-Z])/g, "$1 $2");

        return treated
            .split(" ")
            .map(word => word.charAt(0).toUpperCase() + word.slice(1))
            .join(" ");
    }

    getEquipableItems() {
        if (!this.character || !this.character.inventory) {
            return [];
        }

        const definition = this.getSlotDefinition();
        if (!definition) {
            return [];
        }

        return this.character.inventory.items.filter(item => definition.categories.includes(item.category));
    }

    equipItem(item: Item | null) {
        this.sendMessage({
            type: "CHARACTER_ITEM_EQUIP",
            payload: {
                item: item ? item.id : "",
                slot: this.slot
            }
        });

        this.closed.emit();
    }
}
