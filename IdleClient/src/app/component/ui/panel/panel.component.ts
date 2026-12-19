import { Component, Input } from "@angular/core";
import { CommonModule } from "@angular/common";

@Component({
    selector: "app-panel",
    templateUrl: "./panel.component.html",
    styleUrls: ["./panel.component.scss"],
    imports: [
        CommonModule,
    ],
    host: { "[attr.title]": "null" },
})

export class PanelComponent {
    /** Optional title, shown in a strip at the top of the panel. */
    @Input() title: string = '';
}
