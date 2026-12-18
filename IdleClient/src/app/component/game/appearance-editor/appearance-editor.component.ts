import { Component, EventEmitter, Input, OnInit, Output, inject } from "@angular/core";

import { AppearanceCatalog, AppearanceOption, CharacterAppearance } from "../../../model";

import { AppearanceService } from "../../../service";

import { HeroFigureComponent } from "../hero-figure/hero-figure.component";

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

/** Appearance picker with a live preview. Starts from `appearance` (or the first option of each field) and emits the full appearance on every choice. */
@Component({
    selector: "app-appearance-editor",
    templateUrl: "./appearance-editor.component.html",
    styleUrls: ["./appearance-editor.component.scss"],
    imports: [HeroFigureComponent],
})

export class AppearanceEditorComponent implements OnInit {
    /** Initial appearance; without it, the first catalog option of each field is used. */
    @Input() appearance: CharacterAppearance | null = null;
    @Output() appearanceChange = new EventEmitter<CharacterAppearance>();

    readonly fields = APPEARANCE_FIELDS;
    catalog: AppearanceCatalog | null = null;
    current: CharacterAppearance | null = null;
    failed = false;

    private appearanceService = inject(AppearanceService);

    async ngOnInit(): Promise<void> {
        await this.appearanceService.load();
        this.catalog = this.appearanceService.catalog;

        if (!this.catalog) {
            this.failed = true;
            return;
        }

        this.current = this.appearance ?? this.defaultAppearance(this.catalog);
        this.appearanceChange.emit(this.current);
    }

    options(field: AppearanceField): AppearanceOption[] {
        return this.catalog?.[field.key] ?? [];
    }

    isSelected(field: AppearanceField, option: AppearanceOption): boolean {
        return this.current?.[field.key] === option.id;
    }

    select(field: AppearanceField, option: AppearanceOption): void {
        if (!this.current) {
            return;
        }

        this.current = { ...this.current, [field.key]: option.id };
        this.appearanceChange.emit(this.current);
    }

    private defaultAppearance(catalog: AppearanceCatalog): CharacterAppearance {
        return {
            body: catalog.body[0]?.id ?? "",
            skinTone: catalog.skinTone[0]?.id ?? "",
            hair: catalog.hair[0]?.id ?? "",
            hairColor: catalog.hairColor[0]?.id ?? "",
        };
    }
}
