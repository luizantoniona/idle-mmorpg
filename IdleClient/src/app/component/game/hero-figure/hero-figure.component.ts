import { Component, Input, OnChanges, inject } from "@angular/core";
import { SafeHtml } from "@angular/platform-browser";

import { AppearanceField, CharacterAppearance } from "../../../model";

import { AppearanceArtService, AppearanceService } from "../../../service";

export type HeroPose = "idle" | "battle";

/** Colors the figure tints its layers with, taken from the palettes the character chose. */
export type HeroTints = {
    skin: string;
    hair: string;
    eye: string;
};

type LayerSlot = {
    field: AppearanceField;
    layer: string;
};

const FALLBACK_TINTS: HeroTints = {
    skin: "#e8bf9b",
    hair: "#5a3825",
    eye: "#3f7fbf",
};

const SHIELD_COLOR = "#243238";
const TRIM_COLOR = "#d4af37";
const BLADE_COLOR = "#e8efe6";

const BLADE_PATHS: Record<HeroPose, string> = {
    idle: "M26 -66 L34 -114",
    battle: "M26 -66 L58 -92",
};

const LAYER_ORDER: LayerSlot[] = [
    { field: "hair", layer: "back" },
    { field: "body", layer: "legs" },
    { field: "body", layer: "torso" },
    { field: "body", layer: "arms" },
    { field: "ears", layer: "ears" },
    { field: "face", layer: "face" },
    { field: "nose", layer: "nose" },
    { field: "eyes", layer: "eyes" },
    { field: "mouth", layer: "mouth" },
    { field: "beard", layer: "beard" },
    { field: "hair", layer: "front" },
];

/**
 * Hero figure in SVG, drawn with the feet at the origin. Use it as `<g app-hero-figure>` inside
 * an `<svg>` and position/scale it through the `transform` of the `<g>` itself; it knows nothing about hubs or combat.
 * Every layer (hair, body, ears, face, nose, eyes, mouth, beard) is SVG art served by the server through
 * the appearance catalog, stacked in `LAYER_ORDER` and tinted with the character's skin, hair and eye colors.
 * Nothing is drawn for a layer whose art is not loaded or whose id the catalog does not know.
 */
@Component({
    selector: "g[app-hero-figure]",
    templateUrl: "./hero-figure.component.html",
    styleUrls: ["./hero-figure.component.scss"],
})

export class HeroFigureComponent implements OnChanges {
    /** Character appearance (catalog ids); the art and the colors come from the server catalog. */
    @Input() appearance: CharacterAppearance | null = null;
    @Input() pose: HeroPose = "idle";

    layers: SafeHtml[] = [];

    readonly shieldColor = SHIELD_COLOR;
    readonly trimColor = TRIM_COLOR;
    readonly bladeColor = BLADE_COLOR;

    private appearanceService = inject(AppearanceService);
    private artService = inject(AppearanceArtService);
    private request = 0;

    async ngOnChanges(): Promise<void> {
        const request = ++this.request;

        await this.appearanceService.load();
        await this.artService.load(this.layerImages());

        if (request === this.request) {
            this.layers = this.layerImages()
                .map(idImage => this.artService.art(idImage))
                .filter((art): art is SafeHtml => !!art);
        }
    }

    get tints(): HeroTints {
        return {
            skin: this.paletteColor("skinTone", FALLBACK_TINTS.skin),
            hair: this.paletteColor("hairColor", FALLBACK_TINTS.hair),
            eye: this.paletteColor("eyeColor", FALLBACK_TINTS.eye),
        };
    }

    get blade(): string {
        return BLADE_PATHS[this.pose];
    }

    private paletteColor(field: AppearanceField, fallback: string): string {
        return this.appearanceService.option(field, this.appearance?.[field])?.color ?? fallback;
    }

    private layerImages(): string[] {
        const appearance = this.appearance;

        if (!appearance) {
            return [];
        }

        return LAYER_ORDER
            .map(slot => this.appearanceService.option(slot.field, appearance[slot.field])?.layers?.[slot.layer])
            .filter((idImage): idImage is string => !!idImage);
    }
}
