import { Component, EventEmitter, Input, Output } from "@angular/core";

import { HeroAppearance, HeroFigureComponent } from "../../../../component/game";

export type HotspotTone = "action" | "danger";

/** Ponto clicável sobre a cena; `x` e `y` estão nas coordenadas do desenho (1280 x 900). */
export type SceneHotspot = {
    id: string;
    label: string;
    caption: string;
    x: number;
    y: number;
    tone: HotspotTone;
    active: boolean;
};

/** Ação em andamento, mostrada como barra de progresso sobre o personagem. */
export type SceneActivity = {
    label: string;
    percent: number;
};

const HOTSPOT_WIDTH = 280;
const HOTSPOT_HEIGHT = 90;

@Component({
    selector: "app-hub-scene",
    templateUrl: "./hub-scene.component.html",
    styleUrls: ["./hub-scene.component.scss"],
    imports: [
        HeroFigureComponent,
    ],
})

export class HubSceneComponent {
    @Input() hotspots: SceneHotspot[] = [];
    @Input() activity: SceneActivity | null = null;
    @Input() battle = false;
    @Input() appearance: Partial<HeroAppearance> | null = null;
    @Output() hotspotSelected = new EventEmitter<string>();

    readonly hotspotWidth = HOTSPOT_WIDTH;
    readonly hotspotHeight = HOTSPOT_HEIGHT;

    hotspotX(hotspot: SceneHotspot): number {
        return hotspot.x - HOTSPOT_WIDTH / 2;
    }

    hotspotY(hotspot: SceneHotspot): number {
        return hotspot.y - HOTSPOT_HEIGHT / 2;
    }

    select(hotspot: SceneHotspot) {
        this.hotspotSelected.emit(hotspot.id);
    }
}
