import { Component, OnInit, inject } from "@angular/core";
import { CommonModule } from "@angular/common";
import { FormBuilder, ReactiveFormsModule, Validators } from "@angular/forms";
import { Router } from "@angular/router";

import { ButtonComponent, PanelComponent, InputFieldComponent } from "../../../../component/ui";
import { HeroFigureComponent } from "../../../../component/game";

import { AppearanceCatalog, AppearanceOption, CharacterAppearance } from "../../../../model";

import { APIService, AppearanceService } from "../../../../service";

type AppearanceField = {
    key: keyof CharacterAppearance;
    label: string;
    swatch: boolean;
};

const APPEARANCE_FIELDS: AppearanceField[] = [
    { key: "body", label: "Body", swatch: false },
    { key: "skinTone", label: "Skin", swatch: true },
    { key: "hair", label: "Hair", swatch: false },
    { key: "hairColor", label: "Hair color", swatch: true },
];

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
        HeroFigureComponent
    ],
})

export class CharacterFormComponent implements OnInit {
    fb = inject(FormBuilder);
    router = inject(Router);
    form = this.fb.nonNullable.group({
        name: ['', Validators.required],
        body: ['', Validators.required],
        skinTone: ['', Validators.required],
        hair: ['', Validators.required],
        hairColor: ['', Validators.required],
    });
    error: string | null = null;

    readonly fields = APPEARANCE_FIELDS;
    catalog: AppearanceCatalog | null = null;
    preview: CharacterAppearance | null = null;

    apiService = inject(APIService);
    appearanceService = inject(AppearanceService);

    async ngOnInit() {
        await this.appearanceService.load();
        this.catalog = this.appearanceService.catalog;

        if (!this.catalog) {
            this.error = 'Could not load the appearance options.';
            return;
        }

        for (const { key } of this.fields) {
            this.form.controls[key].setValue(this.catalog[key][0]?.id ?? '');
        }

        this.updatePreview();
    }

    /** Opções do catálogo para o campo de aparência. */
    options(field: AppearanceField): AppearanceOption[] {
        return this.catalog?.[field.key] ?? [];
    }

    /** Marca a opção como escolhida e atualiza a pré-visualização. */
    select(field: AppearanceField, option: AppearanceOption) {
        this.form.controls[field.key].setValue(option.id);
        this.updatePreview();
    }

    isSelected(field: AppearanceField, option: AppearanceOption): boolean {
        return this.form.controls[field.key].value === option.id;
    }

    async handleSubmit() {
        if (this.form.invalid) return;
        this.error = null;

        const { name, body, skinTone, hair, hairColor } = this.form.getRawValue();

        try {
            const loginResponse = await this.apiService.postData<any>('/create', {
                name,
                appearance: { body, skinTone, hair, hairColor }
            });

            if (!loginResponse?.idCharacter) {
                throw new Error('Character creation failed');
            }

            window.location.reload();

        } catch (err: any) {
            console.error('Creation failed:', err);
            this.error = err.message || 'Creation failed.';
        }
    }

    private updatePreview() {
        const { body, skinTone, hair, hairColor } = this.form.getRawValue();
        this.preview = { body, skinTone, hair, hairColor };
    }
}
