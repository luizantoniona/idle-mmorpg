import { Component, Input } from "@angular/core";

import { AppearancePopupComponent, ButtonComponent } from "../../../../component/ui";

import { ChatPopup } from "./popup-chat/chat.popup";

import { Character, Stage } from "../../../../model";

@Component({
    selector: "app-options-panel",
    templateUrl: "./options.panel.html",
    styleUrls: ["./options.panel.scss"],
    imports: [
        ButtonComponent,
        ChatPopup,
        AppearancePopupComponent,
    ],
})

export class OptionsPanel {
    @Input() character!: Character;
    @Input() stage!: Stage;

    showChat = false;
    showAppearance = false;

    onChatClick() {
        this.showChat = true;
    }

    onAppearanceClick() {
        this.showAppearance = true;
    }

    onAppearanceClose() {
        this.showAppearance = false;
    }

    onClose() {
        this.showChat = false;
    }
}
