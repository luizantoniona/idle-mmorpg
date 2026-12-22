import { Component, OnDestroy, OnInit, inject } from "@angular/core";
import { Router } from "@angular/router";
import { Subscription } from "rxjs";

import {
    ActivityBarComponent, ActivityPanel, BagPanel, CharacterDataPanel,
    CharacterSkillsPanel, CombatSceneComponent, DockComponent, HeroPanel,
    HubPanel, HubSceneComponent, OptionsPanel, SalonPanel, ShopPanel, StagePanel, WalletComponent
} from "./component";
import type { ActivityProgress, SceneHotspot } from "./component";

import { EffectsComponent } from "../../component/game";
import { ScreenComponent } from "../../component/ui";

import {
    Action, ActionOption, ActionType, ActivityHotspot, AppearanceEdit, Character, CharacterAppearance, CharacterSkillTree, Combat,
    CombatInstance, HotspotType, Hub, HubCost, IDLE_OPTION_ID, Merchant, MerchantHotspot, SalonHotspot, Spell, Stage, WorldMap, actionTypeOf
} from "../../model";

import { WebsocketService } from "../../service";

import { GameScreen, SCREEN_TITLES } from "./game-screen";

@Component({
    selector: "app-game-page",
    templateUrl: "./game.page.html",
    styleUrls: ["./game.page.scss"],
    imports: [
        ActivityBarComponent,
        ActivityPanel,
        BagPanel,
        CharacterDataPanel,
        CharacterSkillsPanel,
        CombatSceneComponent,
        DockComponent,
        EffectsComponent,
        HeroPanel,
        HubPanel,
        HubSceneComponent,
        OptionsPanel,
        SalonPanel,
        ScreenComponent,
        ShopPanel,
        StagePanel,
        WalletComponent
    ],
})

export class GamePage implements OnInit, OnDestroy {
    private router = inject(Router);
    private websocketService = inject(WebsocketService);

    hotspots: SceneHotspot[] = [];
    activity: ActivityProgress | null = null;
    stage: Stage | null = null;
    worldMap: WorldMap | null = null;
    skillTrees: CharacterSkillTree[] = [];
    combat: Combat | null = null;
    combatRooms: CombatInstance[] = [];
    screen: GameScreen | null = null;
    appearanceEditCost: HubCost | null = null;
    merchantHotspot: MerchantHotspot | null = null;
    salonHotspot: SalonHotspot | null = null;
    activityHotspot: ActivityHotspot | null = null;
    merchant: Merchant | null = null;

    connectionStatus = 'Desconectado';

    private subscriptions = new Subscription();
    private currentCharacter: Character | null = null;
    private currentHub: Hub | null = null;

    get hub(): Hub | null {
        return this.currentHub;
    }

    set hub(value: Hub | null) {
        this.currentHub = value;
        this.hotspots = this.buildHotspots();
    }

    get character(): Character | null {
        return this.currentCharacter;
    }

    set character(value: Character | null) {
        this.currentCharacter = value;
        this.hotspots = this.buildHotspots();
        this.activity = this.buildActivity();
    }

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

            case 'CHARACTER_APPEARANCE':
                if (data.payload?.appearance && data.payload?.editCost) {
                    const edit = data.payload as AppearanceEdit;
                    this.appearanceEditCost = edit.editCost;
                    this.character = {
                        ...this.character!,
                        appearance: edit.appearance,
                    };
                }
                break;

            case 'CHARACTER_BELT':
                if (data.payload?.belt) {
                    this.character = {
                        ...this.character!,
                        belt: data.payload.belt,
                    };
                }
                break;

            case 'CHARACTER_COMBAT':
                if (data.payload?.combat) {
                    if (this.hasJoinedCombat(data.payload.combat)) {
                        this.screen = null;
                    }
                    if (!data.payload.combat.inCombat) {
                        this.combat = null;
                    }
                    this.character = {
                        ...this.character!,
                        combat: data.payload.combat,
                    };
                }
                break;

            case 'COMBAT':
                this.combat = data.payload?.combat ?? null;
                break;

            case 'COMBAT_ROOMS':
                if (Array.isArray(data.payload?.combatInstances)) {
                    this.combatRooms = data.payload.combatInstances;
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
                        outfit: data.payload.outfit ?? {},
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

            case 'CHARACTER_SKILL_TREES':
                if (Array.isArray(data.payload?.trees)) {
                    this.skillTrees = data.payload.trees;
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

            case 'MERCHANT':
                if (typeof data.payload?.hotspot === 'string' && Array.isArray(data.payload?.stock)) {
                    this.merchant = data.payload;
                }
                break;

            case 'WORLD_MAP':
                if (Array.isArray(data.payload?.hubs) && Array.isArray(data.payload?.links)) {
                    this.worldMap = data.payload;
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

    get freeSkillPoints(): number {
        return this.skillTrees.reduce((total, tree) => total + tree.points, 0);
    }

    get inCombat(): boolean {
        return !!this.character?.combat?.inCombat;
    }

    get screenTitle(): string {
        if (this.screen === 'shop' && this.merchantHotspot) {
            return this.merchantHotspot.label;
        }

        if (this.activityHotspot && this.screen === this.activityHotspot.screen) {
            return this.activityHotspot.label;
        }

        return this.screen ? SCREEN_TITLES[this.screen] : '';
    }

    get activityAction(): Action | null {
        return this.activityHotspot ? this.availableAction(this.activityHotspot.actionType) ?? null : null;
    }

    get runningOption(): string | null {
        const current = this.character?.actions?.currentAction;

        if (!this.activityHotspot || current?.type !== this.activityHotspot.actionType) {
            return null;
        }

        return current.selectedOption?.id ?? null;
    }

    private buildHotspots(): SceneHotspot[] {
        const currentType = this.character?.actions?.currentAction?.type;
        const fighting = !!this.character?.combat?.inCombat;

        return (this.hub?.hotspots ?? [])
            .map(definition => {
                const actionType = actionTypeOf(definition);
                const available = !fighting && (actionType === null || !!this.availableAction(actionType));

                return {
                    id: definition.id,
                    type: definition.type,
                    label: definition.label,
                    caption: definition.caption,
                    x: definition.x,
                    y: definition.y,
                    tone: definition.tone,
                    active: available && actionType !== null && actionType === currentType,
                    available,
                    art: definition.art,
                    scale: definition.scale ?? 1,
                };
            })
            .filter(hotspot => hotspot.available || !!hotspot.art);
    }

    private buildActivity(): ActivityProgress | null {
        const actions = this.character?.actions;

        if (!actions?.currentAction || actions.currentAction.type === ActionType.IDLE || actions.duration <= 0 || this.character?.combat?.inCombat) {
            return null;
        }

        return {
            label: actions.currentAction.description,
            percent: Math.min(100, Math.round(actions.counter / actions.duration * 100)),
        };
    }

    toggleScreen(screen: GameScreen): void {
        if (this.screen === screen) {
            this.screen = null;
            return;
        }

        this.openScreen(screen);
    }

    closeScreen(): void {
        this.screen = null;
    }

    leave(): void {
        this.router.navigate(['/account']);
    }

    onHotspotSelected(id: string): void {
        const definition = this.hub?.hotspots.find(candidate => candidate.id === id);
        if (!definition) {
            return;
        }

        switch (definition.type) {
            case HotspotType.TRAIN:
            case HotspotType.MINING:
            case HotspotType.WOODCUTTING:
            case HotspotType.FISHING:
            case HotspotType.HERBALISM:
                this.activityHotspot = definition;
                this.openScreen(definition.screen);
                break;

            case HotspotType.MERCHANT:
                this.selectMerchant(definition);
                this.openScreen(definition.screen);
                break;

            case HotspotType.SALON:
                this.salonHotspot = definition;
                this.openScreen(definition.screen);
                break;

            default:
                this.openScreen(definition.screen);
                break;
        }
    }

    onIdleSelected(): void {
        this.sendMessage({
            type: 'CHARACTER_ACTION_SET',
            payload: { type: ActionType.IDLE, option: IDLE_OPTION_ID },
        });
    }

    onActivityStarted(option: ActionOption): void {
        const action = this.activityAction;

        if (action) {
            this.startAction(action, option);
        }
    }

    onAppearanceConfirmed(appearance: CharacterAppearance): void {
        this.sendMessage({
            type: 'CHARACTER_APPEARANCE_SET',
            payload: { appearance },
        });
    }

    onItemBought(idItem: string): void {
        this.tradeWithMerchant('CHARACTER_ITEM_BUY', idItem);
    }

    onItemSold(idItem: string): void {
        this.tradeWithMerchant('CHARACTER_ITEM_SELL', idItem);
    }

    onSpellCast(spell: Spell): void {
        this.sendMessage({
            type: 'CHARACTER_CAST_SPELL',
            payload: { id: spell.id },
        });
    }

    onBeltUse(slot: number): void {
        this.sendMessage({
            type: 'CHARACTER_BELT_USE',
            payload: { slot },
        });
    }

    private selectMerchant(definition: MerchantHotspot): void {
        this.merchantHotspot = definition;
        this.merchant = null;

        this.sendMessage({ type: 'MERCHANT_OPEN', payload: { hotspot: definition.id } });
    }

    private tradeWithMerchant(type: 'CHARACTER_ITEM_BUY' | 'CHARACTER_ITEM_SELL', idItem: string): void {
        if (!this.merchantHotspot) {
            return;
        }

        this.sendMessage({
            type,
            payload: { hotspot: this.merchantHotspot.id, item: idItem, amount: 1 },
        });
    }

    private openScreen(screen: GameScreen): void {
        this.screen = screen;

        if (screen === 'map') {
            this.sendMessage({ type: 'WORLD_MAP_GET', payload: {} });
        }
    }

    private availableAction(type: number): Action | undefined {
        return this.character?.actions?.availableActions?.find(action => action.type === type);
    }

    private startAction(action: Action, option: ActionOption): void {
        this.sendMessage({
            type: 'CHARACTER_ACTION_SET',
            payload: { type: action.type, option: option.id },
        });
    }

    private hasJoinedCombat(incoming: { inCombat: boolean }): boolean {
        return incoming.inCombat && !this.character?.combat?.inCombat;
    }

    sendMessage(data: any): void {
        this.websocketService.send(data);
    }
}
