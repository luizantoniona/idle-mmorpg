import { Component, Input, Output, EventEmitter } from "@angular/core";
import { CommonModule } from "@angular/common";

import { ImageComponent, TooltipComponent } from "../../ui/";

import { Spell } from "../../../model";

export type SpellType = "healing" | "attack";

@Component({
    selector: "app-spell",
    templateUrl: "./spell.component.html",
    styleUrls: ["./spell.component.scss"],
    imports: [
        CommonModule,
        ImageComponent,
        TooltipComponent,
    ]
})

export class SpellComponent {
    @Input() spell!: Spell;
    /** Marca a magia como sem mana suficiente; o clique continua emitido e o servidor decide. */
    @Input() unaffordable = false;
    @Output() spellClick = new EventEmitter<Spell>();

    Math = Math;

    onClick() {
        this.spellClick.emit(this.spell);
    }

    get type(): SpellType {
        return this.spell.type as SpellType;
    }
}