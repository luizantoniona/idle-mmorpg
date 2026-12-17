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
    /** Padrão `submit` (igual ao `<button>` nativo); use `button` pra não enviar o form. */
    @Input() type: 'button' | 'submit' = 'submit';
    @Output() clickEvent = new EventEmitter<void>();

    onClick() {
        if (!this.disabled) {
            this.clickEvent.emit();
        }
    }
}
