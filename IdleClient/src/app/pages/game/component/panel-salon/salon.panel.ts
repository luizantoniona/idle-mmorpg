import { Component, EventEmitter, Input, Output } from "@angular/core";

import { ButtonComponent, PanelComponent } from "../../../../component/ui";
import { AppearanceEditorComponent } from "../../../../component/game";

import { Character, CharacterAppearance, CharacterWallet, HubCost } from "../../../../model";

const COIN_PREFIX = "coin_";

/** Cabeleireiro: edita a aparência do personagem por um custo em moeda; quem cobra e valida é o servidor. */
@Component({
    selector: "app-salon-panel",
    templateUrl: "./salon.panel.html",
    styleUrls: ["./salon.panel.scss"],
    imports: [
        AppearanceEditorComponent,
        ButtonComponent,
        PanelComponent,
    ],
})

export class SalonPanel {
    @Input() character!: Character;
    /** Preço da edição enviado pelo servidor; enquanto não chega, o botão fica desligado. */
    @Input() editCost: HubCost | null = null;
    /** Emite a aparência escolhida quando o jogador confirma. */
    @Output() confirmed = new EventEmitter<CharacterAppearance>();

    chosen: CharacterAppearance | null = null;

    get coin(): string {
        return this.editCost?.id.startsWith(COIN_PREFIX) ? this.editCost.id.slice(COIN_PREFIX.length) : "";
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

        const owned = this.character.wallet[this.coin as keyof CharacterWallet];

        return owned === undefined || owned >= this.editCost.amount;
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
