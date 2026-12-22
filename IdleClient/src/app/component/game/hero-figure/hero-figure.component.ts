import { Component, Input, OnChanges, inject } from "@angular/core";
import { SafeHtml } from "@angular/platform-browser";

import { AppearanceField, CharacterAppearance, CharacterOutfit } from "../../../model";

import { AppearanceArtService, AppearanceService } from "../../../service";

export type HeroPose = "idle" | "battle";

/** Colors the figure tints its layers with, taken from the palettes the character chose. */
export type HeroTints = {
    skin: string;
    hair: string;
    eye: string;
};

type LayerSlot =
    | { source: "appearance"; field: AppearanceField; layer: string }
    | { source: "outfit"; layer: string };

type HeroLayer = {
    layer: string;
    art: SafeHtml;
};

const FALLBACK_TINTS: HeroTints = {
    skin: "#e8bf9b",
    hair: "#5a3825",
    eye: "#3f7fbf",
};

const WEAPON_LAYER = "weapon";
const WEAPON_HAND = "26 -66";
const WEAPON_BATTLE_ANGLE = 41;

const LAYER_ORDER: LayerSlot[] = [
    { source: "appearance", field: "hair", layer: "back" },
    { source: "appearance", field: "body", layer: "legs" },
    { source: "outfit", layer: "legs" },
    { source: "outfit", layer: "boots" },
    { source: "appearance", field: "body", layer: "torso" },
    { source: "outfit", layer: "torso" },
    { source: "appearance", field: "body", layer: "arms" },
    { source: "outfit", layer: "arms" },
    { source: "outfit", layer: "offhand" },
    { source: "appearance", field: "ears", layer: "ears" },
    { source: "appearance", field: "face", layer: "face" },
    { source: "appearance", field: "nose", layer: "nose" },
    { source: "appearance", field: "eyes", layer: "eyes" },
    { source: "appearance", field: "mouth", layer: "mouth" },
    { source: "appearance", field: "beard", layer: "beard" },
    { source: "appearance", field: "hair", layer: "front" },
    { source: "outfit", layer: "helmet" },
    { source: "outfit", layer: WEAPON_LAYER },
];

/**
 * Hero figure in SVG, drawn with the feet at the origin. Use it as `<g app-hero-figure>` inside
 * an `<svg>` and position/scale it through the `transform` of the `<g>` itself; it knows nothing about hubs or combat.
 * Every layer is SVG art served by the server, stacked in `LAYER_ORDER`: the appearance layers (hair, body, ears,
 * face, nose, eyes, mouth, beard) come from the appearance catalog and are tinted with the character's skin, hair and
 * eye colors; the worn equipment layers (legs, boots, torso, arms, offhand, helmet, weapon) come from the outfit.
 * Nothing is drawn for a layer whose art is not loaded or whose id the catalog does not know. In the battle pose the
 * weapon is turned around the hand.
 */
@Component({
    selector: "g[app-hero-figure]",
    templateUrl: "./hero-figure.component.html",
    styleUrls: ["./hero-figure.component.scss"],
})

export class HeroFigureComponent implements OnChanges {
    /** Character appearance (catalog ids); the art and the colors come from the server catalog. */
    @Input() appearance: CharacterAppearance | null = null;
    /** Worn equipment art (layer to image id), or `null` for a character with nothing visible equipped. */
    @Input() outfit: CharacterOutfit | null = null;
    @Input() pose: HeroPose = "idle";

    layers: HeroLayer[] = [];

    private appearanceService = inject(AppearanceService);
    private artService = inject(AppearanceArtService);
    private request = 0;

    async ngOnChanges(): Promise<void> {
        const request = ++this.request;

        await this.appearanceService.load();
        const images = this.layerImages();
        await this.artService.load(images.map(image => image.idImage));

        if (request === this.request) {
            this.layers = images.flatMap(image => {
                const art = this.artService.art(image.idImage);
                return art ? [{ layer: image.layer, art }] : [];
            });
        }
    }

    layerTransform(layer: HeroLayer): string | null {
        if (layer.layer !== WEAPON_LAYER || this.pose !== "battle") {
            return null;
        }

        return `rotate(${WEAPON_BATTLE_ANGLE} ${WEAPON_HAND})`;
    }

    get tints(): HeroTints {
        return {
            skin: this.paletteColor("skinTone", FALLBACK_TINTS.skin),
            hair: this.paletteColor("hairColor", FALLBACK_TINTS.hair),
            eye: this.paletteColor("eyeColor", FALLBACK_TINTS.eye),
        };
    }

    private paletteColor(field: AppearanceField, fallback: string): string {
        return this.appearanceService.option(field, this.appearance?.[field])?.color ?? fallback;
    }

    private layerImages(): { layer: string; idImage: string }[] {
        const appearance = this.appearance;

        if (!appearance) {
            return [];
        }

        return LAYER_ORDER.flatMap(slot => {
            const idImage = slot.source === "outfit"
                ? this.outfit?.[slot.layer]
                : this.appearanceService.option(slot.field, appearance[slot.field])?.layers?.[slot.layer];

            return idImage ? [{ layer: slot.layer, idImage }] : [];
        });
    }
}
