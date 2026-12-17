import { Component, EventEmitter, Input, Output } from "@angular/core";

import { ButtonComponent, PopupComponent } from "../../../../component/ui";

import { Action, ActionOption } from "../../../../model";

@Component({
    selector: "app-action-choice-popup",
    templateUrl: "./action-choice.popup.html",
    styleUrls: ["./action-choice.popup.scss"],
    imports: [
        ButtonComponent,
        PopupComponent,
    ],
})

export class ActionChoicePopup {
    @Input() action: Action | null = null;
    @Output() chosen = new EventEmitter<ActionOption>();
    @Output() closed = new EventEmitter<void>();

    optionText(option: ActionOption): string {
        return `Skill level ${option.minSkillLevel}+ · ${option.experience} XP`;
    }
}
