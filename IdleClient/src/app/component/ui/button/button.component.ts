import { Component, EventEmitter, Input, Output } from "@angular/core";

@Component({
    selector: "app-button",
    templateUrl: "./button.component.html",
    styleUrls: ["./button.component.scss"],
    imports: []
})

export class ButtonComponent {
    @Input() text: string = '';
    @Input() disabled: boolean = false;
    @Input() compact: boolean = false;
    /** Defaults to `submit` (like the native `<button>`); use `button` to avoid submitting the form. */
    @Input() type: 'button' | 'submit' = 'submit';
    @Output() clickEvent = new EventEmitter<void>();

    onClick() {
        if (!this.disabled) {
            this.clickEvent.emit();
        }
    }
}
