import { Component, Input, OnChanges, inject } from "@angular/core";

import { ButtonComponent, LoadingComponent } from "../../../../component/ui";
import { MapCamera, PanZoomDirective, ZOOM_STEP } from "../../../../component/game";
import type { MapRect } from "../../../../component/game";

import { Character, HotspotType, HubCost, WorldMap, WorldMapHub } from "../../../../model";

import { CurrencyService, WebsocketService } from "../../../../service";

import { FEATURE_ICONS, FeatureIcon, LOCK_ICON_PATH } from "./feature-icon";

const ICON_SIZE = 24;
const GLYPH_SCALE = 0.7;
const BADGE_RADIUS = 13;
const BADGE_STEP = 30;
const BADGES_PER_ROW = 4;
const BADGES_OFFSET_Y = 52;
const LABEL_OFFSET_Y = 44;

const PLANE_MARGIN = 90;
const LOCATE_ZOOM = 2.2;

type LegendItem = {
    kind: "current" | "completed" | "unlocked" | "locked";
    label: string;
};

const LEGEND: LegendItem[] = [
    { kind: "current", label: "You are here" },
    { kind: "completed", label: "Completed" },
    { kind: "unlocked", label: "Unlocked" },
    { kind: "locked", label: "Locked" },
];

@Component({
    selector: "app-hub-panel",
    templateUrl: "./hub.panel.html",
    styleUrls: ["./hub.panel.scss"],
    imports: [
        ButtonComponent,
        LoadingComponent,
        PanZoomDirective,
    ],
})

export class HubPanel implements OnChanges {
    @Input() character!: Character;
    @Input() worldMap: WorldMap | null = null;

    readonly camera = new MapCamera();

    readonly lockIconPath = LOCK_ICON_PATH;
    readonly labelOffsetY = LABEL_OFFSET_Y;
    readonly badgeRadius = BADGE_RADIUS;
    readonly glyphTransform = `translate(${-ICON_SIZE * GLYPH_SCALE / 2} ${-ICON_SIZE * GLYPH_SCALE / 2}) scale(${GLYPH_SCALE})`;
    readonly legend = LEGEND;

    selectedId: string | null = null;

    private located = false;
    private websocketService = inject(WebsocketService);
    private currencyService = inject(CurrencyService);

    constructor() {
        this.currencyService.load();
    }

    ngOnChanges(): void {
        this.camera.setBounds(this.planeBounds());

        if (!this.located && this.current) {
            this.located = true;
            this.locate();
        }
    }

    zoomIn(): void {
        this.camera.zoomBy(ZOOM_STEP);
    }

    zoomOut(): void {
        this.camera.zoomBy(1 / ZOOM_STEP);
    }

    fit(): void {
        this.camera.fit();
    }

    locate(): void {
        if (this.current) {
            this.camera.centerOn(this.current, LOCATE_ZOOM);
        }
    }

    /** Only the hotspot types some discovered hub has, so the legend grows with the world and not with the icon table. */
    get featureLegend(): FeatureIcon[] {
        const present = new Set(this.worldMap?.hubs.flatMap(hub => hub.features) ?? []);

        return (Object.keys(FEATURE_ICONS) as HotspotType[])
            .filter(type => present.has(type))
            .map(type => FEATURE_ICONS[type]);
    }

    get current(): WorldMapHub | null {
        return this.worldMap?.hubs.find(hub => hub.current) ?? null;
    }

    get selected(): WorldMapHub | null {
        return this.worldMap?.hubs.find(hub => hub.id === this.selectedId) ?? null;
    }

    linkPosition(hubId: string): WorldMapHub | undefined {
        return this.worldMap?.hubs.find(hub => hub.id === hubId);
    }

    isLinkLit(from: string, to: string): boolean {
        return !!this.linkPosition(from)?.unlocked && !!this.linkPosition(to)?.unlocked;
    }

    icons(hub: WorldMapHub): FeatureIcon[] {
        return hub.features
            .map(feature => FEATURE_ICONS[feature as HotspotType])
            .filter((icon): icon is FeatureIcon => !!icon);
    }

    /** Centers the badges in rows of `BADGES_PER_ROW` above the hub, the first row closest to it. */
    badgeTransform(hub: WorldMapHub, index: number): string {
        const row = Math.floor(index / BADGES_PER_ROW);
        const inRow = Math.min(BADGES_PER_ROW, this.icons(hub).length - row * BADGES_PER_ROW);
        const column = index % BADGES_PER_ROW;
        const x = hub.x + (column - (inRow - 1) / 2) * BADGE_STEP;
        const y = hub.y - BADGES_OFFSET_Y - row * BADGE_STEP;

        return `translate(${x} ${y})`;
    }

    lockTransform(hub: WorldMapHub): string {
        return `translate(${hub.x - ICON_SIZE / 4} ${hub.y - ICON_SIZE / 4}) scale(0.5)`;
    }

    select(hub: WorldMapHub): void {
        this.selectedId = this.selectedId === hub.id ? null : hub.id;
    }

    costText(costs: HubCost[]): string {
        return costs.map(cost => `${cost.amount} ${this.currencyService.find(cost.type)?.symbol ?? cost.id ?? cost.type}`).join(", ");
    }

    meetsRequirements(hub: WorldMapHub): boolean {
        return !!hub.unlock && hub.unlock.requires.every(requirement => requirement.met);
    }

    canUnlock(hub: WorldMapHub): boolean {
        return !!hub.unlock && hub.adjacent && this.character.progression.level >= hub.unlock.minLevel && this.meetsRequirements(hub);
    }

    canTravel(hub: WorldMapHub): boolean {
        return hub.unlocked && hub.adjacent && !hub.current;
    }

    onTravel(hub: WorldMapHub): void {
        this.selectedId = null;
        this.sendMessage({
            type: 'CHARACTER_HUB_TRAVEL',
            payload: { hub: hub.id },
        });
    }

    onUnlock(hub: WorldMapHub): void {
        this.sendMessage({
            type: 'CHARACTER_HUB_UNLOCK',
            payload: { hub: hub.id },
        });
    }

    /** The plane the server declares, grown to take in every hub (with room for its badges and name) at the edges. */
    private planeBounds(): MapRect {
        const hubs = this.worldMap?.hubs ?? [];
        const plane: MapRect = { x: 0, y: 0, width: this.worldMap?.width ?? 0, height: this.worldMap?.height ?? 0 };

        if (!hubs.length) {
            return plane;
        }

        const minX = Math.min(plane.x, ...hubs.map(hub => hub.x - PLANE_MARGIN));
        const minY = Math.min(plane.y, ...hubs.map(hub => hub.y - PLANE_MARGIN));
        const maxX = Math.max(plane.x + plane.width, ...hubs.map(hub => hub.x + PLANE_MARGIN));
        const maxY = Math.max(plane.y + plane.height, ...hubs.map(hub => hub.y + PLANE_MARGIN));

        return { x: minX, y: minY, width: maxX - minX, height: maxY - minY };
    }

    private sendMessage(data: any): void {
        this.websocketService.send(data);
    }
}
