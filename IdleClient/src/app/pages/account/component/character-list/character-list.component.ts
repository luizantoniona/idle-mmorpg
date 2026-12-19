import { Component, Input, Output, EventEmitter } from "@angular/core";
import { CommonModule } from "@angular/common";

import { CharacterCardComponent } from "../character-card/character-card.component";

import type { Character } from "../../../../model";

/** Grid of the account's characters; clicking a card only selects it, `selectedId` says which one is selected. */
@Component({
    selector: "app-character-list",
    templateUrl: "./character-list.component.html",
    styleUrls: ["./character-list.component.scss"],
    imports: [
        CommonModule,
        CharacterCardComponent,
    ],
})

export class CharacterListComponent {
    @Input() characters: Character[] = [];
    @Input() selectedId: number | null = null;
    @Output() onSelect = new EventEmitter<Character>();

    selectCharacter(character: Character) {
        this.onSelect.emit(character);
    }
}
