import { NgTemplateOutlet } from "@angular/common";
import { Component, EventEmitter, HostListener, Input, OnChanges, Output, SimpleChanges, inject } from "@angular/core";

import { HeroFigureComponent, SCENE_HEIGHT, SCENE_WIDTH, SceneViewportDirective } from "../../../../component/game";

import { CharacterAppearance, HotspotType, HubSceneLayer } from "../../../../model";

import { ImageCacheService, SizedImage } from "../../../../service";

import { FEATURE_ICONS } from "../panel-hub/feature-icon";

export type HotspotTone = "action" | "danger";

/** Clickable point over the scene; `x` and `y` are in drawing coordinates (1280 x 900). */
export type SceneHotspot = {
    id: string;
    type: HotspotType;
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
    icon: string;
    x: number;
    y: number;
};

type BackdropLayer = {
    key: string;
    box: ArtBox;
    parallax: number;
    front: boolean;
    mirrored: boolean;
};

const PARALLAX_SHIFT = 60;
const LEGACY_LAYER_WIDTH = SCENE_WIDTH;
const HOTSPOT_WIDTH = 280;
const HOTSPOT_HEIGHT = 90;
const MARKER_GAP = 12;
const PAD_RADIUS_X = 78;
const PAD_RADIUS_Y = 18;
const DEFAULT_HERO: ScenePoint = { x: 400, y: 698 };

/**
 * Hub scene drawn in a 1280 x 900 SVG: the backdrop layers, buildings and hero
 * ordered by their base, the front layers, markers and the current action bar. The art comes from the server
 * through image ids (`backdrop` and the points' `art`). Each layer is centered on the scene and aligned to its floor,
 * so it can be wider than the scene; it shifts with the pointer by its `parallax`. A layer no wider than the scene
 * is mirrored to the sides, like the single background used to be.
 */
@Component({
    selector: "app-hub-scene",
    templateUrl: "./hub-scene.component.html",
    styleUrls: ["./hub-scene.component.scss"],
    imports: [
        HeroFigureComponent,
        NgTemplateOutlet,
        SceneViewportDirective,
    ],
})

export class HubSceneComponent implements OnChanges {
    @Input() hotspots: SceneHotspot[] = [];
    @Input() activity: SceneActivity | null = null;
    @Input() battle = false;
    @Input() appearance: CharacterAppearance | null = null;
    @Input() backdrop: HubSceneLayer[] = [];
    @Input() hero: ScenePoint | null = null;
    @Output() hotspotSelected = new EventEmitter<string>();
    /** Emits when the player stops the current activity from its progress bar. */
    @Output() activityStopped = new EventEmitter<void>();

    readonly sceneWidth = SCENE_WIDTH;
    readonly sceneHeight = SCENE_HEIGHT;
    readonly hotspotWidth = HOTSPOT_WIDTH;
    readonly hotspotHeight = HOTSPOT_HEIGHT;
    readonly padRadiusX = PAD_RADIUS_X;
    readonly padRadiusY = PAD_RADIUS_Y;

    backLayers: BackdropLayer[] = [];
    frontLayers: BackdropLayer[] = [];
    pointerShift = 0;
    layers: SceneLayer[] = [];
    markers: SceneMarker[] = [];
    pads: SceneHotspot[] = [];
    hoveredId: string | null = null;

    private imageCache = inject(ImageCacheService);
    private backdropLoad = 0;
    private images = new Map<string, SizedImage>();
    private requested = new Set<string>();
    private failed = new Set<string>();

    ngOnChanges(changes: SimpleChanges): void {
        if (changes['backdrop']) {
            this.loadBackdrop();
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

    /** Marks the hotspot as pointed at, so its building, ground pad and marker highlight together. */
    hover(id: string): void {
        this.hoveredId = id;
    }

    unhover(): void {
        this.hoveredId = null;
    }

    /** Tracks the pointer across the window, so the shift also works while a screen or the battle covers the scene. */
    @HostListener("window:pointermove", ["$event"])
    onPointerMove(event: PointerEvent): void {
        this.pointerShift = (event.clientX / window.innerWidth) * 2 - 1;
    }

    parallaxOffset(layer: BackdropLayer): number {
        return this.pointerShift * layer.parallax * PARALLAX_SHIFT;
    }

    private async loadBackdrop(): Promise<void> {
        const load = ++this.backdropLoad;

        this.backLayers = [];
        this.frontLayers = [];

        try {
            const images = await Promise.all(this.backdrop.map(layer => this.imageCache.loadSizedImage(layer.image)));

            if (load !== this.backdropLoad) {
                return;
            }

            const drawn = this.backdrop.map((layer, index) => this.backdropLayer(layer, images[index], index));

            this.backLayers = drawn.filter(layer => !layer.front);
            this.frontLayers = drawn.filter(layer => layer.front);

        } catch (e) {
            console.error("Erro ao carregar as camadas da cena:", e);
        }
    }

    private backdropLayer(layer: HubSceneLayer, image: SizedImage, index: number): BackdropLayer {
        return {
            key: `${index}-${layer.image}`,
            box: { src: image.src, x: (SCENE_WIDTH - image.width) / 2, y: SCENE_HEIGHT - image.height, width: image.width, height: image.height },
            parallax: layer.parallax,
            front: layer.front,
            mirrored: image.width <= LEGACY_LAYER_WIDTH,
        };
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
        this.pads = this.hotspots.filter(hotspot => hotspot.available && this.isReadyToMark(hotspot) && !this.hasDrawnArt(hotspot));
    }

    private hasDrawnArt(hotspot: SceneHotspot): boolean {
        return !!hotspot.art && this.images.has(hotspot.art);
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
        const buildingHeight = image ? image.height * hotspot.scale : PAD_RADIUS_Y;

        return {
            hotspot,
            icon: FEATURE_ICONS[hotspot.type].path,
            x: hotspot.x,
            y: hotspot.y - buildingHeight - MARKER_GAP - HOTSPOT_HEIGHT,
        };
    }
}
