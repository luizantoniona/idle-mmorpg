import { Component, EventEmitter, Input, Output } from "@angular/core";

import { ButtonComponent, ImageComponent } from "../../../../component/ui";

import { Action, ActionOption } from "../../../../model";

/** Screen of one activity: its art and the options the character can run, with start and stop. */
@Component({
    selector: "app-activity-panel",
    templateUrl: "./activity.panel.html",
    styleUrls: ["./activity.panel.scss"],
    imports: [
        ButtonComponent,
        ImageComponent,
    ],
})

export class ActivityPanel {
    @Input() action: Action | null = null;
    /** Image id of the banner: the one of the hotspot when it has its own, otherwise the one of the action. */
    @Input() art: string | null = null;
    /** Id of the option of this action that is running now, or `null` when none of them is. */
    @Input() runningOption: string | null = null;
    /** Progress of the running cycle, from 0 to 100. */
    @Input() percent = 0;
    /** Emits the option the player wants to run. */
    @Output() started = new EventEmitter<ActionOption>();
    @Output() stopped = new EventEmitter<void>();

    isRunning(option: ActionOption): boolean {
        return option.id === this.runningOption;
    }

    isLocked(option: ActionOption): boolean {
        return option.minSkillLevel > (this.action?.skillLevel ?? 0);
    }

    durationText(option: ActionOption): string {
        return `${option.duration} s`;
    }
}
