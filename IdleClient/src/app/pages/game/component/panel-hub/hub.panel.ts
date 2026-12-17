import { Component, Input, inject } from "@angular/core";

import { ButtonComponent, LoadingComponent, PanelComponent } from "../../../../component/ui";

import { Character, Hub, HubRoute } from "../../../../model";

import { WebsocketService } from "../../../../service";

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

    private websocketService = inject(WebsocketService);

    sendMessage(data: any): void {
        this.websocketService.send(data);
    }

    costText(route: HubRoute): string {
        return route.cost.map((cost) => `${cost.amount} ${cost.id}`).join(", ");
    }

    canUnlock(route: HubRoute): boolean {
        return !!this.character?.progression && this.character.progression.level >= route.minLevel;
    }

    onTravel(route: HubRoute) {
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
