import { Component, EventEmitter, Output, inject } from "@angular/core";
import { CommonModule } from "@angular/common";
import { FormBuilder, ReactiveFormsModule, Validators } from "@angular/forms";
import { Router } from "@angular/router";

import { ButtonComponent, PanelComponent, InputFieldComponent } from "../../../../component/ui";
import { AppearanceEditorComponent } from "../../../../component/game";

import { CharacterAppearance } from "../../../../model";

import { APIService } from "../../../../service";

@Component({
    selector: "app-character-form",
    templateUrl: "./character-form.component.html",
    styleUrls: ["./character-form.component.scss"],
    imports: [
        CommonModule,
        ReactiveFormsModule,
        PanelComponent,
        InputFieldComponent,
        ButtonComponent,
        AppearanceEditorComponent
    ],
})

export class CharacterFormComponent {
    /** Emits once the server has created the character. */
    @Output() created = new EventEmitter<void>();

    fb = inject(FormBuilder);
    router = inject(Router);
    form = this.fb.nonNullable.group({
        name: ['', Validators.required],
    });
    error: string | null = null;
    appearance: CharacterAppearance | null = null;

    apiService = inject(APIService);

    async handleSubmit() {
        if (this.form.invalid || !this.appearance) return;
        this.error = null;

        try {
            const loginResponse = await this.apiService.postData<any>('/create', {
                name: this.form.getRawValue().name,
                appearance: this.appearance
            });

            if (!loginResponse?.idCharacter) {
                throw new Error('Character creation failed');
            }

            this.created.emit();

        } catch (err: any) {
            console.error('Creation failed:', err);
            this.error = err.message || 'Creation failed.';
        }
    }
}
