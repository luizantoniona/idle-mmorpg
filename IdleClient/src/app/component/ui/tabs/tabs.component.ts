import { Component, EventEmitter, Input, Output } from "@angular/core";

export type TabItem = {
    id: string;
    label: string;
};

@Component({
    selector: "app-tabs",
    templateUrl: "./tabs.component.html",
    styleUrls: ["./tabs.component.scss"],
})

export class TabsComponent {
    @Input() tabs: TabItem[] = [];
    @Input() active: string = '';
    @Output() activeChange = new EventEmitter<string>();

    select(id: string) {
        if (id !== this.active) {
            this.activeChange.emit(id);
        }
    }
}
