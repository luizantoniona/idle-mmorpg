import { Component, Input, inject } from "@angular/core";

import { ButtonComponent, CardComponent, PanelComponent } from "../../../../component/ui";

import { Character, CombatInstance } from "../../../../model";

import { WebsocketService } from "../../../../service";

/** Lists the stage's open combat rooms and lets the player create a new one or join one. */
@Component({
    selector: "app-combat-rooms-panel",
    templateUrl: "./combat-rooms.panel.html",
    styleUrls: ["./combat-rooms.panel.scss"],
    imports: [
        ButtonComponent,
        CardComponent,
        PanelComponent,
    ],
})

export class CombatRoomsPanel {
    @Input() character!: Character;
    @Input() rooms: CombatInstance[] = [];

    private websocketService = inject(WebsocketService);

    get autoRepeatText(): string {
        return this.character?.combat?.autoRepeat ? "Auto repeat: on" : "Auto repeat: off";
    }

    onCreate(): void {
        this.websocketService.send({ type: 'COMBAT_ROOM_CREATE', payload: {} });
    }

    onJoin(roomId: string): void {
        this.websocketService.send({ type: 'COMBAT_ROOM_ENTER', payload: { roomId } });
    }

    onAutoRepeat(): void {
        this.websocketService.send({
            type: 'COMBAT_ROOM_AUTO',
            payload: { enabled: !this.character.combat.autoRepeat },
        });
    }
}
