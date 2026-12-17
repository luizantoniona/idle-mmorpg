import { Component, Input, inject } from "@angular/core";

import { ButtonComponent, LoadingComponent, PanelComponent } from "../../../../component/ui";

import { Character, Hub, HubRoute } from "../../../../model";

import { WebsocketService } from "../../../../service";

type MapNode = {
    route: HubRoute;
    x: number;
    y: number;
};

// Área do desenho (viewBox 400x260): o hub atual fica no centro e as rotas numa elipse em volta.
const CENTER_X = 200;
const CENTER_Y = 120;
const RADIUS_X = 140;
const RADIUS_Y = 78;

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
    @Input() hub!: Hub;
    @Input() routes: HubRoute[] = [];

    readonly centerX = CENTER_X;
    readonly centerY = CENTER_Y;

    selectedId: string | null = null;

    private websocketService = inject(WebsocketService);

    /** O servidor só manda os hubs ligados ao atual, então o mapa é uma estrela em volta dele. */
    get nodes(): MapNode[] {
        const count = this.routes.length;

        return this.routes.map((route, index) => {
            const angle = -Math.PI / 2 + (index * 2 * Math.PI) / count;

            return {
                route,
                x: CENTER_X + RADIUS_X * Math.cos(angle),
                y: CENTER_Y + RADIUS_Y * Math.sin(angle),
            };
        });
    }

    get selected(): HubRoute | null {
        return this.routes.find(route => route.id === this.selectedId) ?? null;
    }

    sendMessage(data: any): void {
        this.websocketService.send(data);
    }

    select(route: HubRoute) {
        this.selectedId = this.selectedId === route.id ? null : route.id;
    }

    costText(route: HubRoute): string {
        return route.cost.map((cost) => `${cost.amount} ${cost.id}`).join(", ");
    }

    canUnlock(route: HubRoute): boolean {
        return !!this.character?.progression && this.character.progression.level >= route.minLevel;
    }

    onTravel(route: HubRoute) {
        this.selectedId = null;
        this.sendMessage({
            type: 'CHARACTER_HUB_TRAVEL',
            payload: { hub: route.id },
        });
    }

    onUnlock(route: HubRoute) {
        this.sendMessage({
            type: 'CHARACTER_HUB_UNLOCK',
            payload: { hub: route.id },
        });
    }
}
