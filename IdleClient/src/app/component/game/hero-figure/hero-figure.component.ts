import { Component, Input, inject } from "@angular/core";

import { CharacterAppearance } from "../../../model";

import { AppearanceService } from "../../../service";

/** Cores da figura, uma por parte. `skin` e `hair` vêm das paletas escolhidas na criação; o resto é fixo até o equipamento ficar visível. */
export type HeroAppearance = {
    legs: string;
    body: string;
    trim: string;
    glow: string;
    shield: string;
    blade: string;
    skin: string;
    hair: string;
};

export type HeroPose = "idle" | "battle";

type HairShape = {
    back?: string;
    front?: string;
};

export const DEFAULT_APPEARANCE: HeroAppearance = {
    legs: "#2a3d44",
    body: "#3d5a63",
    trim: "#d4af37",
    glow: "#00f0ff",
    shield: "#243238",
    blade: "#e8efe6",
    skin: "#e8bf9b",
    hair: "#5a3825",
};

const BLADE_PATHS: Record<HeroPose, string> = {
    idle: "M34 -96 L44 -40",
    battle: "M34 -96 L56 -60",
};

const BODY_WIDTHS: Record<string, number> = {
    slim: 0.85,
    sturdy: 1.1,
};

const DEFAULT_BODY_WIDTH = 1;

const HAIR_CAP = "M-16.5 -124 A17 17 0 0 1 16.5 -124 Q0 -131 -16.5 -124Z";

const HAIR_SHAPES: Record<string, HairShape> = {
    short: { front: HAIR_CAP },
    long: { back: "M-19 -124 Q-23 -98 -15 -90 L15 -90 Q23 -98 19 -124Z", front: HAIR_CAP },
    ponytail: { back: "M12 -128 Q38 -124 32 -92 Q28 -110 14 -114Z", front: HAIR_CAP },
    spiky: { front: "M-16.5 -124 L-16 -140 L-9 -131 L-4 -146 L2 -132 L8 -144 L12 -130 L18 -138 L16.5 -124 Q0 -131 -16.5 -124Z" },
    bald: {},
};

const DEFAULT_HAIR_SHAPE = HAIR_SHAPES["short"];

/**
 * Figura do herói em SVG, desenhada com os pés na origem. Use como `<g app-hero-figure>` dentro
 * de um `<svg>` e posicione/escale pelo `transform` do próprio `<g>`; não conhece hub nem combate.
 * Desenha por camadas (cabelo de trás, corpo, cabeça, cabelo da frente, escudo e lâmina) a partir da
 * aparência do personagem; sem ela, ou com ids que não conhece, usa o padrão.
 */
@Component({
    selector: "g[app-hero-figure]",
    templateUrl: "./hero-figure.component.html",
    styleUrls: ["./hero-figure.component.scss"],
})

export class HeroFigureComponent {
    /** Aparência do personagem (ids do catálogo); as cores vêm do catálogo do servidor. */
    @Input() appearance: CharacterAppearance | null = null;
    @Input() pose: HeroPose = "idle";

    private appearanceService = inject(AppearanceService);

    constructor() {
        this.appearanceService.load();
    }

    get look(): HeroAppearance {
        return {
            ...DEFAULT_APPEARANCE,
            skin: this.appearanceService.option("skinTone", this.appearance?.skinTone)?.color ?? DEFAULT_APPEARANCE.skin,
            hair: this.appearanceService.option("hairColor", this.appearance?.hairColor)?.color ?? DEFAULT_APPEARANCE.hair,
        };
    }

    get bodyWidth(): number {
        return BODY_WIDTHS[this.appearance?.body ?? ""] ?? DEFAULT_BODY_WIDTH;
    }

    get hairShape(): HairShape {
        return HAIR_SHAPES[this.appearance?.hair ?? ""] ?? DEFAULT_HAIR_SHAPE;
    }

    get blade(): string {
        return BLADE_PATHS[this.pose];
    }
}
