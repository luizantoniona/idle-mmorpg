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
    /** Marks the spell as lacking mana; the click is still emitted and the server decides. */
    @Input() unaffordable = false;
    @Output() spellClick = new EventEmitter<Spell>();

    onClick() {
        this.spellClick.emit(this.spell);
    }

    get cooling(): boolean {
        return this.spell.count < this.spell.cooldown;
    }

    /** Whole seconds left of the recharge: the share of ticks still missing, applied to the recharge in seconds, so it does not depend on the tick rate. */
    get remainingSeconds(): number {
        const { cooldown, count, cooldownSeconds } = this.spell;

        return cooldown > 0 ? Math.ceil(cooldownSeconds * (cooldown - count) / cooldown) : 0;
    }

    get type(): SpellType {
        return this.spell.type as SpellType;
    }
}