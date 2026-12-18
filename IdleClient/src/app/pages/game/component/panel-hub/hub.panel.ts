import { Component, Input, inject } from "@angular/core";

import { ButtonComponent, LoadingComponent, PanelComponent } from "../../../../component/ui";

import { Character, HotspotType, HubCost, WorldMap, WorldMapHub } from "../../../../model";

import { CurrencyService, WebsocketService } from "../../../../service";

import { ACTIVITY_ICONS, ActivityIcon, LOCK_ICON_PATH } from "./activity-icon";

const ICON_SIZE = 24;
const ICON_SCALE = 0.85;
const ICON_STEP = 24;
const ICON_OFFSET_Y = 54;
const LABEL_OFFSET_Y = 44;

@Component({
    selector: "app-hub-panel",
    templateUrl: "./hub.panel.html",
    styleUrls: ["./hub.panel.scss"],
    imports: [
        ButtonComponent,
        LoadingComponent,
        PanelComponent,
    ],
})

export class HubPanel {
    @Input() character!: Character;
    @Input() worldMap: WorldMap | null = null;

    readonly lockIconPath = LOCK_ICON_PATH;
    readonly labelOffsetY = LABEL_OFFSET_Y;
    readonly iconScale = ICON_SCALE;

    selectedId: string | null = null;

    private websocketService = inject(WebsocketService);
    private currencyService = inject(CurrencyService);

    constructor() {
        this.currencyService.load();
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

    icons(hub: WorldMapHub): ActivityIcon[] {
        return hub.activities
            .map(activity => ACTIVITY_ICONS[activity as HotspotType])
            .filter((icon): icon is ActivityIcon => !!icon);
    }

    iconTransform(hub: WorldMapHub, index: number): string {
        const count = this.icons(hub).length;
        const x = hub.x + (index - (count - 1) / 2) * ICON_STEP - (ICON_SIZE * ICON_SCALE) / 2;
        const y = hub.y - ICON_OFFSET_Y;

        return `translate(${x} ${y}) scale(${ICON_SCALE})`;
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

    private sendMessage(data: any): void {
        this.websocketService.send(data);
    }
}
