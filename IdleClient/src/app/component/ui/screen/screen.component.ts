import { Component, EventEmitter, Input, Output } from "@angular/core";

import { ButtonComponent } from "../button/button.component";

/** Painel grande que abre sobre a cena do jogo, deixando a doca visível embaixo. */
@Component({
    selector: "app-screen",
    templateUrl: "./screen.component.html",
    styleUrls: ["./screen.component.scss"],
    imports: [
        ButtonComponent,
    ],
})

export class ScreenComponent {
    @Input() title = '';
    @Input() visible = false;
    @Output() closed = new EventEmitter<void>();

    close() {
        this.closed.emit();
    }
}
