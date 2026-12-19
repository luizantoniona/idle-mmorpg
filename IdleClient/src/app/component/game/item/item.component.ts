import { Component, EventEmitter, Input, Output } from "@angular/core";
import { CommonModule } from "@angular/common";

import { ButtonComponent, ImageComponent, TooltipComponent } from "../../ui";

import { SlotIconComponent } from "../slot-icon/slot-icon.component";

import { Item } from "../../../model";

export type ItemMode = "inventory" | "slot" | "equip";

@Component({
    selector: "app-item",
    templateUrl: "./item.component.html",
    styleUrls: ["./item.component.scss"],
    imports: [
        CommonModule,
        ButtonComponent,
        ImageComponent,
        SlotIconComponent,
        TooltipComponent,
    ],
})

export class ItemComponent {
    @Input() item!: Item;
    @Input() slot?: string;
    @Input() mode: ItemMode = "inventory";

    @Output() use = new EventEmitter<any>();
    @Output() equip = new EventEmitter<any>();

    onClick() {
        if (this.mode === "slot") {
            this.equip.emit(this.slot ?? null);

        } else if (this.mode === "inventory") {
            this.use.emit(this.item);

        } else {
            this.equip.emit(this.item ?? null);
        }
    }
}
