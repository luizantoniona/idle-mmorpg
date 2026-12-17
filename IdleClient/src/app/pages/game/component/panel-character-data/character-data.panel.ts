import { Component, Input } from "@angular/core";
import { CommonModule } from "@angular/common";

import { BarComponent, LoadingComponent } from "../../../../component/ui";

import { Character } from "../../../../model";

@Component({
    selector: "app-character-data-panel",
    templateUrl: "./character-data.panel.html",
    styleUrls: ["./character-data.panel.scss"],
    imports: [
        CommonModule,
        BarComponent,
        LoadingComponent,
    ],
})

export class CharacterDataPanel {
    @Input() character!: Character;
}
