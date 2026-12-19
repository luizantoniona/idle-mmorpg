import { Component, EventEmitter, Input, OnChanges, Output, SimpleChanges, inject } from "@angular/core";

import { HeroFigureComponent, SCENE_HEIGHT, SCENE_WIDTH, SceneViewportDirective } from "../../../../component/game";

import { CharacterAppearance } from "../../../../model";

import { ImageCacheService, SizedImage } from "../../../../service";

export type HotspotTone = "action" | "danger";

/** Clickable point over the scene; `x` and `y` are in drawing coordinates (1280 x 900). */
export type SceneHotspot = {
    id: string;
    label: string;
    caption: string;
    x: number;
    y: number;
    tone: HotspotTone;
    active: boolean;
    available: boolean;
    art?: string;
    scale: number;
};

/** Action in progress, shown as a progress bar over the character. */
export type SceneActivity = {
    label: string;
    percent: number;
};

/** Position of the hero's feet in drawing coordinates. */
export type ScenePoint = {
    x: number;
    y: number;
};

type ArtBox = {
    src: string;
    x: number;
    y: number;
    width: number;
    height: number;
};

type SceneLayer = {
    key: string;
    baseY: number;
    hotspot: SceneHotspot | null;
    box: ArtBox | null;
};

type SceneMarker = {
    hotspot: SceneHotspot;
    x: number;
    y: number;
    anchored: boolean;
};

const HOTSPOT_WIDTH = 280;
const HOTSPOT_HEIGHT = 90;
const MARKER_GAP = 12;
const DEFAULT_HERO: ScenePoint = { x: 400, y: 698 };

/**
 * Hub scene drawn in a 1280 x 900 SVG: background, buildings and hero
 * ordered by their base, markers and the current action bar. The art comes from the server
 * through image ids (`background` and the points' `art`).
 */
@Component({
    selector: "app-hub-scene",
    templateUrl: "./hub-scene.component.html",
    styleUrls: ["./hub-scene.component.scss"],
    imports: [
        HeroFigureComponent,
        SceneViewportDirective,
    ],
})

export class HubSceneComponent implements OnChanges {
    @Input() hotspots: SceneHotspot[] = [];
    @Input() activity: SceneActivity | null = null;
    @Input() battle = false;
    @Input() appearance: CharacterAppearance | null = null;
    @Input() background: string | null = null;
    @Input() hero: ScenePoint | null = null;
    @Output() hotspotSelected = new EventEmitter<string>();
    /** Emits when the player stops the current activity from its progress bar. */
    @Output() activityStopped = new EventEmitter<void>();

    readonly sceneWidth = SCENE_WIDTH;
    readonly sceneHeight = SCENE_HEIGHT;
    readonly hotspotWidth = HOTSPOT_WIDTH;
    readonly hotspotHeight = HOTSPOT_HEIGHT;

    backgroundSrc: string | null = null;
    layers: SceneLayer[] = [];
    markers: SceneMarker[] = [];

    private imageCache = inject(ImageCacheService);
    private images = new Map<string, SizedImage>();
    private requested = new Set<string>();
    private failed = new Set<string>();

    ngOnChanges(changes: SimpleChanges): void {
        if (changes['background']) {
            this.backgroundSrc = null;
            this.loadBackground();
        }

        this.hotspots.forEach(hotspot => this.loadArt(hotspot.art));
        this.rebuild();
    }

    get heroPoint(): ScenePoint {
        return this.hero ?? DEFAULT_HERO;
    }

    markerX(marker: SceneMarker): number {
        return marker.x - HOTSPOT_WIDTH / 2;
    }

    select(hotspot: SceneHotspot): void {
        if (hotspot.available) {
            this.hotspotSelected.emit(hotspot.id);
        }
    }

    private async loadBackground(): Promise<void> {
        const wanted = this.background;

        if (!wanted) {
            return;
        }

        try {
            const image = await this.imageCache.loadSizedImage(wanted);

            if (wanted === this.background) {
                this.backgroundSrc = image.src;
            }

        } catch (e) {
            console.error("Erro ao carregar o fundo da cena:", e);
        }
    }

    private async loadArt(art: string | undefined): Promise<void> {
        if (!art || this.requested.has(art)) {
            return;
        }

        this.requested.add(art);

        try {
            this.images.set(art, await this.imageCache.loadSizedImage(art));
            this.rebuild();

        } catch (e) {
            console.error("Erro ao carregar a arte da construção:", e);
            this.failed.add(art);
            this.rebuild();
        }
    }

    private rebuild(): void {
        const buildings = this.hotspots
            .filter(hotspot => hotspot.art && this.images.has(hotspot.art))
            .map(hotspot => this.buildingLayer(hotspot));

        const hero: SceneLayer = { key: 'hero', baseY: this.heroPoint.y, hotspot: null, box: null };

        this.layers = [...buildings, hero].sort((first, second) => first.baseY - second.baseY);
        this.markers = this.hotspots
            .filter(hotspot => hotspot.available && this.isReadyToMark(hotspot))
            .map(hotspot => this.marker(hotspot));
    }

    private buildingLayer(hotspot: SceneHotspot): SceneLayer {
        const image = this.images.get(hotspot.art!)!;
        const width = image.width * hotspot.scale;
        const height = image.height * hotspot.scale;

        return {
            key: `building-${hotspot.id}`,
            baseY: hotspot.y,
            hotspot,
            box: { src: image.src, x: hotspot.x - width / 2, y: hotspot.y - height, width, height },
        };
    }

    private isReadyToMark(hotspot: SceneHotspot): boolean {
        return !hotspot.art || this.images.has(hotspot.art) || this.failed.has(hotspot.art);
    }

    private marker(hotspot: SceneHotspot): SceneMarker {
        const image = hotspot.art ? this.images.get(hotspot.art) : undefined;

        if (!image) {
            return { hotspot, x: hotspot.x, y: hotspot.y - HOTSPOT_HEIGHT / 2, anchored: false };
        }

        return { hotspot, x: hotspot.x, y: hotspot.y - image.height * hotspot.scale - MARKER_GAP - HOTSPOT_HEIGHT, anchored: true };
    }
}
