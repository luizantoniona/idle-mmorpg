import { Component, Input } from "@angular/core";

import { PanelComponent } from "../../../../component/ui";
import { HeroFigureComponent } from "../../../../component/game";

import { Character } from "../../../../model";

import { CharacterDataPanel } from "../panel-character-data/character-data.panel";

/** Ficha do herói: figura, nome, nível e as barras de vida, mana, estamina e experiência. */
@Component({
    selector: "app-hero-panel",
    templateUrl: "./hero.panel.html",
    styleUrls: ["./hero.panel.scss"],
    imports: [
        CharacterDataPanel,
        HeroFigureComponent,
        PanelComponent,
    ],
})

export class HeroPanel {
    @Input() character!: Character;
}
