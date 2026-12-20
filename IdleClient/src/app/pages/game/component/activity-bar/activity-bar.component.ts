import { Component, EventEmitter, Input, Output } from "@angular/core";

/** Action in progress: its label and how much of it is done. */
export type ActivityProgress = {
    label: string;
    percent: number;
};

/** Progress bar of the current action, with a button to stop it. Renders nothing while there is no action. */
@Component({
    selector: "app-activity-bar",
    templateUrl: "./activity-bar.component.html",
    styleUrls: ["./activity-bar.component.scss"],
})

export class ActivityBarComponent {
    @Input() activity: ActivityProgress | null = null;
    /** Emits when the player stops the current activity. */
    @Output() stopped = new EventEmitter<void>();
}
