import { Component, Input } from "@angular/core";

/**
 * Aparência do herói, uma cor por parte. Ainda não vem do servidor: sem ela a figura usa
 * `DEFAULT_APPEARANCE`. Quando o catálogo de aparência existir (corpo, cabelo, equipamento
 * visível), as camadas novas entram aqui sem mudar quem usa a figura.
 */
export type HeroAppearance = {
    legs: string;
    body: string;
    trim: string;
    glow: string;
    shield: string;
    blade: string;
};

export type HeroPose = "idle" | "battle";

export const DEFAULT_APPEARANCE: HeroAppearance = {
    legs: "#2a3d44",
    body: "#3d5a63",
    trim: "#d4af37",
    glow: "#00f0ff",
    shield: "#243238",
    blade: "#e8efe6",
};

const BLADE_PATHS: Record<HeroPose, string> = {
    idle: "M34 -96 L44 -40",
    battle: "M34 -96 L56 -60",
};

/**
 * Figura do herói em SVG, desenhada com os pés na origem. Use como `<g app-hero-figure>` dentro
 * de um `<svg>` e posicione/escale pelo `transform` do próprio `<g>`; não conhece hub nem combate.
 */
@Component({
    selector: "g[app-hero-figure]",
    templateUrl: "./hero-figure.component.html",
    styleUrls: ["./hero-figure.component.scss"],
})

export class HeroFigureComponent {
    @Input() appearance: Partial<HeroAppearance> | null = null;
    @Input() pose: HeroPose = "idle";

    get look(): HeroAppearance {
        return { ...DEFAULT_APPEARANCE, ...this.appearance };
    }

    get blade(): string {
        return BLADE_PATHS[this.pose];
    }
}
