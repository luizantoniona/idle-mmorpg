import { Component, EventEmitter, Input, Output, inject } from "@angular/core";

import { ButtonComponent, ImageComponent, PanelComponent } from "../../../../component/ui";
import { AppearanceEditorComponent } from "../../../../component/game";

import { Character, CharacterAppearance, Currency, HubCost } from "../../../../model";

import { CurrencyService } from "../../../../service";

/** Barber: edits the character's appearance for a fee; the server charges and validates. */
@Component({
    selector: "app-salon-panel",
    templateUrl: "./salon.panel.html",
    styleUrls: ["./salon.panel.scss"],
    imports: [
        AppearanceEditorComponent,
        ButtonComponent,
        ImageComponent,
        PanelComponent,
    ],
})

export class SalonPanel {
    @Input() character!: Character;
    /** Edit price sent by the server; until it arrives, the button stays disabled. */
    @Input() editCost: HubCost | null = null;
    /** Emits the chosen appearance when the player confirms. */
    @Output() confirmed = new EventEmitter<CharacterAppearance>();

    chosen: CharacterAppearance | null = null;

    private currencyService = inject(CurrencyService);

    constructor() {
        this.currencyService.load();
    }

    get currency(): Currency | undefined {
        return this.editCost ? this.currencyService.find(this.editCost.type) : undefined;
    }

    get changed(): boolean {
        const current = this.character.appearance;
        const chosen = this.chosen;

        return !!chosen && (
            chosen.body !== current.body ||
            chosen.skinTone !== current.skinTone ||
            chosen.hair !== current.hair ||
            chosen.hairColor !== current.hairColor
        );
    }

    get affordable(): boolean {
        if (!this.editCost) {
            return false;
        }

        const currency = this.currency;

        return !currency || (this.character.wallet[currency.type] ?? 0) >= this.editCost.amount;
    }

    get canConfirm(): boolean {
        return this.changed && this.affordable;
    }

    confirm(): void {
        if (this.chosen && this.canConfirm) {
            this.confirmed.emit(this.chosen);
        }
    }
}
