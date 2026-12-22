import { Component, EventEmitter, Input, Output } from "@angular/core";

import { BeltComponent, SpellComponent } from "../../../../component/game";

import { Character, Item, Spell } from "../../../../model";

type SpellSlot = {
    key: string;
    spell?: Spell;
};

const SPELL_SLOTS = 6;

/**
 * Quick-use bar of the dock: the known spells on the left and the consumable belt on the right.
 * Only the first `SPELL_SLOTS` spells fit; the rest is counted in `hiddenSpells` until the slots become assignable.
 */
@Component({
    selector: "app-hotbar",
    templateUrl: "./hotbar.component.html",
    styleUrls: ["./hotbar.component.scss"],
    imports: [
        BeltComponent,
        SpellComponent,
    ],
})

export class HotbarComponent {
    @Input() character!: Character;
    @Output() spellCast = new EventEmitter<Spell>();
    /** Emits the index of the belt slot the player clicked. */
    @Output() beltUse = new EventEmitter<number>();

    get spellSlots(): SpellSlot[] {
        const spells = (this.character?.spells ?? []).slice(0, SPELL_SLOTS);
        const slots: SpellSlot[] = spells.map(spell => ({ key: `spell-${spell.id}`, spell }));

        for (let index = slots.length; index < SPELL_SLOTS; index++) {
            slots.push({ key: `empty-${index}` });
        }

        return slots;
    }

    get bagItems(): Item[] {
        return this.character?.inventory?.items ?? [];
    }

    get hiddenSpells(): Spell[] {
        return (this.character?.spells ?? []).slice(SPELL_SLOTS);
    }

    get hiddenSpellsTitle(): string {
        return this.hiddenSpells.map(spell => spell.name).join(", ");
    }
}
