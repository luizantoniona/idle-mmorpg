import { Component, EventEmitter, Input, OnInit, Output, inject } from "@angular/core";

import { AppearanceCatalog, AppearanceField, AppearanceOption, CharacterAppearance } from "../../../model";

import { AppearanceService } from "../../../service";

import { HeroFigureComponent } from "../hero-figure/hero-figure.component";

type AppearanceFieldEntry = {
    key: AppearanceField;
    label: string;
};

const APPEARANCE_FIELDS: AppearanceFieldEntry[] = [
    { key: "body", label: "Body" },
    { key: "skinTone", label: "Skin" },
    { key: "face", label: "Face" },
    { key: "ears", label: "Ears" },
    { key: "nose", label: "Nose" },
    { key: "eyes", label: "Eyes" },
    { key: "eyeColor", label: "Eye color" },
    { key: "mouth", label: "Mouth" },
    { key: "hair", label: "Hair" },
    { key: "hairColor", label: "Hair color" },
    { key: "beard", label: "Beard" },
];

/**
 * Appearance picker with a live preview. Starts from `appearance` (or the first option of each field) and emits the full appearance on every choice.
 * With `salonOnly`, only the fields the server lets the salon change are shown; the others keep the values of `appearance`.
 */
@Component({
    selector: "app-appearance-editor",
    templateUrl: "./appearance-editor.component.html",
    styleUrls: ["./appearance-editor.component.scss"],
    imports: [HeroFigureComponent],
})

export class AppearanceEditorComponent implements OnInit {
    /** Initial appearance; without it, the first catalog option of each field is used. */
    @Input() appearance: CharacterAppearance | null = null;
    /** Shows only the fields the salon can edit, according to the catalog. */
    @Input() salonOnly = false;
    @Output() appearanceChange = new EventEmitter<CharacterAppearance>();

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

    get fields(): AppearanceFieldEntry[] {
        const salonFields = this.catalog?.salonFields ?? [];

        return this.salonOnly ? APPEARANCE_FIELDS.filter(field => salonFields.includes(field.key)) : APPEARANCE_FIELDS;
    }

    /** The visible fields in two halves, drawn on each side of the preview when there is room. */
    get fieldGroups(): AppearanceFieldEntry[][] {
        const fields = this.fields;
        const half = Math.ceil(fields.length / 2);

        return [fields.slice(0, half), fields.slice(half)];
    }

    options(field: AppearanceFieldEntry): AppearanceOption[] {
        return this.catalog?.options[field.key] ?? [];
    }

    isSelected(field: AppearanceFieldEntry, option: AppearanceOption): boolean {
        return this.current?.[field.key] === option.id;
    }

    select(field: AppearanceFieldEntry, option: AppearanceOption): void {
        if (!this.current) {
            return;
        }

        this.current = { ...this.current, [field.key]: option.id };
        this.appearanceChange.emit(this.current);
    }

    private defaultAppearance(catalog: AppearanceCatalog): CharacterAppearance {
        const firstOptions = APPEARANCE_FIELDS.map(field => [field.key, catalog.options[field.key][0]?.id ?? ""]);

        return Object.fromEntries(firstOptions) as CharacterAppearance;
    }
}
