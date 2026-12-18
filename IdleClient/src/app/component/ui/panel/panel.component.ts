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
    /** Título opcional, mostrado numa faixa no topo do painel. */
    @Input() title: string = '';
}
