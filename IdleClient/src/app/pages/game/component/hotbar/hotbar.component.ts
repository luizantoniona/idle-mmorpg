import { Component, EventEmitter, Input, Output } from "@angular/core";

import { SpellComponent } from "../../../../component/game";

import { Action, ActionType, Character, Spell } from "../../../../model";

type HotbarSlot = {
    key: string;
    action?: Action;
    spell?: Spell;
};

const MIN_SLOTS = 6;

@Component({
    selector: "app-hotbar",
    templateUrl: "./hotbar.component.html",
    styleUrls: ["./hotbar.component.scss"],
    imports: [
        SpellComponent,
    ],
})

export class HotbarComponent {
    @Input() character!: Character;
    @Output() idleSelected = new EventEmitter<void>();
    @Output() actionPicked = new EventEmitter<Action>();
    @Output() spellCast = new EventEmitter<Spell>();

    get slots(): HotbarSlot[] {
        const actions = (this.character?.actions?.availableActions ?? []).filter(action => action.type !== ActionType.IDLE);
        const spells = this.character?.spells ?? [];

        const slots: HotbarSlot[] = [
            ...actions.map(action => ({ key: `action-${action.type}`, action })),
            ...spells.map(spell => ({ key: `spell-${spell.id}`, spell })),
        ];

        for (let index = slots.length + 1; index < MIN_SLOTS; index++) {
            slots.push({ key: `empty-${index}` });
        }

        return slots;
    }

    get idle(): boolean {
        const type = this.character?.actions?.currentAction?.type;
        return type === undefined || type === ActionType.IDLE || type === ActionType.UNKNOWN;
    }

    isCurrent(action: Action): boolean {
        return this.character?.actions?.currentAction?.type === action.type;
    }
}
