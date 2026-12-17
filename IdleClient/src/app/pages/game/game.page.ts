import { Component, OnDestroy, OnInit, inject } from "@angular/core";
import { Router } from "@angular/router";
import { Subscription } from "rxjs";

import {
    CharacterActionPanel, CharacterDataPanel, CharacterEquipmentPanel, CharacterInventoryPanel,
    CharacterSkillsPanel, CharacterSpellsPanel,
    CombatPanel, HubPanel, OptionsPanel, StagePanel
} from "./component";

import { TabItem, TabsComponent } from "../../component/ui";

import { Character, CombatInstance, Hub, HubRoute, Stage } from "../../model";

import { WebsocketService } from "../../service";

@Component({
    selector: "app-game-page",
    templateUrl: "./game.page.html",
    styleUrls: ["./game.page.scss"],
    imports: [
        CharacterActionPanel,
        CharacterDataPanel,
        CharacterEquipmentPanel,
        CharacterInventoryPanel,
        CharacterSkillsPanel,
        CharacterSpellsPanel,
        CombatPanel,
        HubPanel,
        OptionsPanel,
        StagePanel,
        TabsComponent
    ],
})

export class GamePage implements OnInit, OnDestroy {
    private router = inject(Router);
    private websocketService = inject(WebsocketService);

    character: Character | null = null;
    stage: Stage | null = null;
    hub: Hub | null = null;
    hubRoutes: HubRoute[] = [];
    combatInstances: CombatInstance[] = [];

    sections: TabItem[] = [
        { id: 'home', label: 'Home' },
        { id: 'hero', label: 'Hero' },
        { id: 'combat', label: 'Combat' },
        { id: 'map', label: 'Map' },
    ];
    section = 'home';

    heroTabs: TabItem[] = [
        { id: 'items', label: 'Items' },
        { id: 'skills', label: 'Skills' },
        { id: 'spells', label: 'Spells' },
    ];
    heroTab = 'items';

    connectionStatus = 'Desconectado';

    private subscriptions = new Subscription();

    ngOnInit(): void {
        const navState = this.router.currentNavigation()?.extras.state;
        const passedCharacter = navState?.['character'] as Character | undefined;

        if (passedCharacter) {
            this.character = passedCharacter;
            localStorage.setItem('selectedCharacter', JSON.stringify(passedCharacter));

        } else {
            const stored = localStorage.getItem('selectedCharacter');
            if (stored) {
                try {
                    this.character = JSON.parse(stored);
                } catch (err) {
                    console.error('Failed to parse stored character:', err);
                }
            }
        }

        if (!this.character) {
            console.error('Character data not found in navigation state or storage.');
            this.router.navigate(['/']);
            return;
        }

        this.subscriptions.add(
            this.websocketService.messages$.subscribe((msg) => this.handleMessage(msg))
        );

        try {
            this.websocketService.connect(this.character.idCharacter);

        } catch (err) {
            console.error('Erro ao conectar WebSocket:', err);
            this.connectionStatus = 'Erro';
            this.router.navigate(['/account']);
        }
    }

    ngOnDestroy(): void {
        this.subscriptions.unsubscribe();
        this.websocketService.close();
    }

    handleMessage(data: any): void {
        console.log('Message:', data);
        switch (data.type) {
            case 'CHARACTER':
                if (data.payload) {
                    this.character = data.payload as Character;
                }
                break;

            case 'CHARACTER_ACTIONS':
                if (data.payload?.actions) {
                    this.character = {
                        ...this.character!,
                        actions: data.payload.actions,
                    };
                }
                break;

            case 'CHARACTER_COMBAT':
                if (data.payload?.combat) {
                    if (this.hasJoinedCombat(data.payload.combat)) {
                        this.section = 'combat';
                    }
                    this.character = {
                        ...this.character!,
                        combat: data.payload.combat,
                    };
                }
                break;

            case 'CHARACTER_EFFECTS':
                if (Array.isArray(data.payload?.effects)) {
                    this.character = {
                        ...this.character!,
                        effects: data.payload.effects,
                    };
                }
                break;

            case 'CHARACTER_EQUIPMENT':
                if (data.payload?.equipment) {
                    this.character = {
                        ...this.character!,
                        equipment: data.payload.equipment,
                    };
                }
                break;

            case 'CHARACTER_INVENTORY':
                if ('inventory' in data.payload) {
                    this.character = {
                        ...this.character!,
                        inventory: data.payload.inventory,
                    };
                }
                break;

            case 'CHARACTER_PROGRESSION':
                if (data.payload?.progression) {
                    this.character = {
                        ...this.character!,
                        progression: data.payload.progression,
                    };
                }
                break;

            case 'CHARACTER_SKILLS':
                if (Array.isArray(data.payload?.skills)) {
                    this.character = {
                        ...this.character!,
                        skills: data.payload.skills,
                    };
                }
                break;

            case 'CHARACTER_SPELLS':
                if (data.payload?.spells) {
                    this.character = {
                        ...this.character!,
                        spells: data.payload.spells,
                    };
                }
                break;

            case 'CHARACTER_STAGE':
                if (data.payload?.stage) {
                    this.character = {
                        ...this.character!,
                        stage: data.payload.stage,
                    };
                }
                break;

            case 'CHARACTER_VITALS':
                if (data.payload?.vitals) {
                    this.character = {
                        ...this.character!,
                        vitals: data.payload.vitals,
                    };
                }
                break;

            case 'CHARACTER_WALLET':
                if (data.payload?.wallet) {
                    this.character = {
                        ...this.character!,
                        wallet: data.payload.wallet,
                    };
                }
                break;

            case 'HUB':
                if (data.payload?.hub) {
                    this.hub = data.payload.hub;
                }
                break;

            case 'HUB_ROUTES':
                if (Array.isArray(data.payload?.routes)) {
                    this.hubRoutes = data.payload.routes;
                }
                break;

            case 'STAGE':
                if (data.payload?.stage) {
                    this.stage = data.payload.stage;
                }
                if (this.stage) {
                    this.stage.objectives = data.payload?.objectives ?? [];
                }
                break;

            default:
                break;
        }
    }

    private hasJoinedCombat(incoming: { inCombat: boolean }): boolean {
        return incoming.inCombat && !this.character?.combat?.inCombat;
    }

    sendMessage(data: any): void {
        this.websocketService.send(data);
    }
}
