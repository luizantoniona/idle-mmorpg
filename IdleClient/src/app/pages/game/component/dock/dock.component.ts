import { Component, EventEmitter, Input, Output } from "@angular/core";

import { HotbarComponent } from "../hotbar/hotbar.component";

import { Action, Character, Spell } from "../../../../model";

import { DOCK_SCREENS, GameScreen } from "../../game-screen";

@Component({
    selector: "app-dock",
    templateUrl: "./dock.component.html",
    styleUrls: ["./dock.component.scss"],
    imports: [
        HotbarComponent,
    ],
})

export class DockComponent {
    @Input() character!: Character;
    @Input() activeScreen: GameScreen | null = null;

    /** Pontos de skill ainda não gastos, somando todas as árvores; aparecem como selo no botão Hero. */
    @Input() heroPoints = 0;

    @Output() screenSelected = new EventEmitter<GameScreen>();
    @Output() idleSelected = new EventEmitter<void>();
    @Output() actionPicked = new EventEmitter<Action>();
    @Output() spellCast = new EventEmitter<Spell>();
    @Output() leave = new EventEmitter<void>();

    readonly screens = DOCK_SCREENS;

    get name(): string {
        return this.character?.name ?? "...";
    }

    get level(): number | null {
        return this.character?.progression?.level ?? null;
    }

    pendingOf(screen: GameScreen): number {
        return screen === "hero" ? this.heroPoints : 0;
    }
}
