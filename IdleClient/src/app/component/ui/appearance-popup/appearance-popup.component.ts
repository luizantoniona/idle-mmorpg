import { AsyncPipe } from "@angular/common";
import { Component, EventEmitter, Input, Output } from "@angular/core";

import { ThemeManager } from "../../../manager";
import { Theme } from "../../../theme";

import { ButtonComponent } from "../button/button.component";
import { PopupComponent } from "../popup/popup.component";

@Component({
    selector: "app-appearance-popup",
    templateUrl: "./appearance-popup.component.html",
    styleUrls: ["./appearance-popup.component.scss"],
    imports: [
        AsyncPipe,
        ButtonComponent,
        PopupComponent,
    ],
})

export class AppearancePopupComponent {
    @Input() visible = false;
    @Output() closed = new EventEmitter<void>();

    readonly settings$;

    constructor(private themeManager: ThemeManager) {
        this.settings$ = this.themeManager.settings$;
    }

    get themes(): readonly Theme[] {
        return this.themeManager.themes;
    }

    get currentTheme(): Theme {
        return this.themeManager.theme;
    }

    onTheme(themeId: string) {
        this.themeManager.setTheme(themeId);
    }

    onAccent(event: Event) {
        this.themeManager.setAccent((event.target as HTMLInputElement).value);
    }

    onAccentReset() {
        this.themeManager.setAccent(null);
    }

    onReduceMotion(event: Event) {
        this.themeManager.setReduceMotion((event.target as HTMLInputElement).checked);
    }

    onReset() {
        this.themeManager.reset();
    }
}
