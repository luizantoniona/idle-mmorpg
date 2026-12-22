import { Component, EventEmitter, Input, OnChanges, OnDestroy, Output, SimpleChanges, inject } from "@angular/core";

import { ImageComponent } from "../../../../component/ui";
import { BeltComponent, CombatActorComponent, EffectsComponent, HeroFigureComponent, SceneViewportDirective, SpellComponent } from "../../../../component/game";

import { Character, CharacterAppearance, CharacterOutfit, Combat, CombatInstance, Creature, CreatureArt, Item, Spell } from "../../../../model";

import { WebsocketService } from "../../../../service";

type Fighter = {
    key: string;
    name: string;
    x: number;
    y: number;
    tagY: number;
    health: number;
    maxHealth: number;
    mana: number;
    maxMana: number;
    stamina: number;
    maxStamina: number;
    attackPercent: number;
    attackCounter: number;
    own: boolean;
    art?: CreatureArt;
    artBox?: ArtBox;
    appearance?: CharacterAppearance;
    outfit?: CharacterOutfit;
};

type ArtBox = {
    x: number;
    y: number;
    width: number;
    height: number;
    shadowRadiusX: number;
    shadowRadiusY: number;
};

type FighterVitals = {
    health: number;
    maxHealth: number;
    mana: number;
    maxMana: number;
    stamina: number;
    maxStamina: number;
};

type Popup = {
    id: number;
    text: string;
    heal: boolean;
    x: number;
    y: number;
};

type Formation = {
    originX: number;
    step: number;
    perRow: number;
    tagOffset: number;
};

const FEET_Y = 716;
const ART_SCALE = 1.5;
const TAG_CLEARANCE = 81;
const SHADOW_WIDTH_RATIO = 0.4;
const SHADOW_FLATNESS = 0.18;
const ROW_GAP = 56;
const POPUP_GAP = 6;
const POPUP_LIFETIME_MS = 1500;
const MIN_VISIBLE_DAMAGE = 0.05;
const MIN_VISIBLE_HEAL = 1;
const FRACTION_DIGITS = 1;
const ATTACK_ANIMATION_MS = 280;
const HURT_ANIMATION_MS = 300;
const RUNNING = 'RUNNING';

const PARTY_FORMATION: Formation = { originX: 250, step: 170, perRow: 3, tagOffset: 281 };
const CREATURE_FORMATION: Formation = { originX: 840, step: 150, perRow: 3, tagOffset: 211 };

/**
 * Battle drawn over the hub scene: party on the left, creatures on the right and the action bar below.
 * In `lobby` mode (no room joined yet) only the player's own character is drawn, and the open rooms of
 * the stage are listed on the right to join one or create a new one.
 */
@Component({
    selector: "app-combat-scene",
    templateUrl: "./combat-scene.component.html",
    styleUrls: ["./combat-scene.component.scss"],
    imports: [
        BeltComponent,
        CombatActorComponent,
        EffectsComponent,
        HeroFigureComponent,
        ImageComponent,
        SceneViewportDirective,
        SpellComponent,
    ],
})

export class CombatSceneComponent implements OnChanges, OnDestroy {
    @Input() character!: Character;
    @Input() combat: Combat | null = null;
    @Input() lobby = false;
    /** Open rooms of the stage, listed in the lobby. */
    @Input() rooms: CombatInstance[] = [];
    @Output() spellCast = new EventEmitter<Spell>();
    /** Emits the index of the belt slot the player clicked. */
    @Output() beltUse = new EventEmitter<number>();
    /** Emits when the player leaves the lobby without joining a room. */
    @Output() lobbyClosed = new EventEmitter<void>();

    party: Fighter[] = [];
    creatures: Fighter[] = [];
    fighters: Fighter[] = [];
    popups: Popup[] = [];

    private websocketService = inject(WebsocketService);
    private lastHealth = new Map<string, number>();
    private lastAttackCounter = new Map<string, number>();
    private lastState = '';
    private attacking = new Map<string, ReturnType<typeof setTimeout>>();
    private hurt = new Map<string, ReturnType<typeof setTimeout>>();
    private timers = new Set<ReturnType<typeof setTimeout>>();
    private nextPopupId = 0;

    ngOnChanges(changes: SimpleChanges): void {
        if (changes['combat'] || (this.lobby && (changes['lobby'] || changes['character']))) {
            this.updateFighters();
        }
    }

    ngOnDestroy(): void {
        this.timers.forEach(timer => clearTimeout(timer));
        this.attacking.forEach(timer => clearTimeout(timer));
        this.hurt.forEach(timer => clearTimeout(timer));
    }

    isAttacking(fighter: Fighter): boolean {
        return this.attacking.has(fighter.key);
    }

    isHurt(fighter: Fighter): boolean {
        return this.hurt.has(fighter.key);
    }

    get state(): string {
        return this.combat?.state ?? 'WAITING';
    }

    get waiting(): boolean {
        return this.state === 'WAITING';
    }

    get finished(): boolean {
        return this.state === 'FINISHED';
    }

    get won(): boolean {
        return this.combat?.result === 'VICTORY';
    }

    get ready(): boolean {
        const own = this.combat?.characters.find(member => member.idCharacter === this.character.idCharacter);
        return !!own?.ready;
    }

    get bagItems(): Item[] {
        return this.character?.inventory?.items ?? [];
    }

    get autoRepeat(): boolean {
        return !!this.character?.combat?.autoRepeat;
    }

    get inRoom(): boolean {
        return !!this.combat && !!this.character?.combat?.inCombat;
    }

    get headline(): string {
        if (this.lobby && !this.inRoom) {
            return 'Choose a room';
        }

        if (this.waiting) {
            return 'Waiting for the party';
        }

        if (this.finished) {
            return this.won ? 'Round won' : 'Round lost';
        }

        return 'Round in progress';
    }

    get chip(): string {
        if (this.lobby && !this.inRoom) {
            return 'LOBBY';
        }

        if (this.waiting) {
            return 'READY CHECK';
        }

        if (this.finished) {
            return this.won ? 'VICTORY' : 'DEFEAT';
        }

        return 'FIGHTING';
    }

    /** The player's current mana in the room; outside it, the character's mana applies. */
    get ownMana(): number {
        const own = this.party.find(member => member.own);
        return own ? own.mana : this.character.vitals.mana;
    }

    canCast(spell: Spell): boolean {
        return this.ownMana >= spell.manaCost;
    }

    onCreateRoom(): void {
        this.websocketService.send({ type: 'COMBAT_ROOM_CREATE', payload: {} });
    }

    onJoinRoom(roomId: string): void {
        this.websocketService.send({ type: 'COMBAT_ROOM_ENTER', payload: { roomId } });
    }

    onReady(): void {
        this.websocketService.send({ type: 'COMBAT_ROOM_READY', payload: { ready: !this.ready } });
    }

    onAutoRepeat(): void {
        this.websocketService.send({ type: 'COMBAT_ROOM_AUTO', payload: { enabled: !this.autoRepeat } });
    }

    onLeave(): void {
        this.websocketService.send({ type: 'COMBAT_ROOM_EXIT', payload: {} });
    }

    private updateFighters(): void {
        if (!this.combat) {
            this.showLobbyParty();
            return;
        }

        this.party = this.combat.characters.map((member, index) => ({
            ...this.fighter(
                `character-${member.idCharacter}`, member.name, member.vitals, member.combat, index, PARTY_FORMATION,
                member.idCharacter === this.character.idCharacter
            ),
            appearance: member.appearance,
            outfit: member.outfit,
        }));

        this.creatures = this.combat.creatures.map((creature, index) => this.creatureFighter(creature, index));

        this.fighters = [...this.party, ...this.creatures];
        this.fighters.forEach(fighter => this.showHealthChange(fighter));
        this.fighters.forEach(fighter => this.detectAttack(fighter));
        this.lastState = this.state;
    }

    private creatureFighter(creature: Creature, index: number): Fighter {
        const fighter = this.fighter(`creature-${creature.id}`, creature.name, creature.vitals, creature.combat, index, CREATURE_FORMATION, false);
        const [viewBoxX, viewBoxY, viewBoxWidth, viewBoxHeight] = creature.art.viewBox;
        const shadowRadiusX = viewBoxWidth * ART_SCALE * SHADOW_WIDTH_RATIO;
        const artBox: ArtBox = {
            x: viewBoxX * ART_SCALE,
            y: viewBoxY * ART_SCALE,
            width: viewBoxWidth * ART_SCALE,
            height: viewBoxHeight * ART_SCALE,
            shadowRadiusX,
            shadowRadiusY: shadowRadiusX * SHADOW_FLATNESS,
        };

        return {
            ...fighter,
            art: creature.art,
            artBox,
            tagY: fighter.y - Math.max(CREATURE_FORMATION.tagOffset, artBox.height + TAG_CLEARANCE),
        };
    }

    private showLobbyParty(): void {
        const own: Fighter[] = this.lobby ? [{
            ...this.fighter(
                `character-${this.character.idCharacter}`, this.character.name, this.character.vitals, this.character.combat, 0, PARTY_FORMATION, true
            ),
            appearance: this.character.appearance,
            outfit: this.character.outfit,
        }] : [];

        this.party = own;
        this.creatures = [];
        this.fighters = own;
        this.lastHealth.clear();
        this.lastAttackCounter.clear();
        this.lastState = '';
    }

    /** The attack counter goes back to zero when the blow lands; it only counts with the round running in both frames, otherwise a round restart would look like an attack. */
    private detectAttack(fighter: Fighter): void {
        const previous = this.lastAttackCounter.get(fighter.key);
        this.lastAttackCounter.set(fighter.key, fighter.attackCounter);

        const running = this.state === RUNNING && this.lastState === RUNNING;
        if (running && previous !== undefined && fighter.attackCounter < previous) {
            this.trigger(this.attacking, fighter.key, ATTACK_ANIMATION_MS);
        }
    }

    private trigger(effects: Map<string, ReturnType<typeof setTimeout>>, key: string, duration: number): void {
        clearTimeout(effects.get(key));
        effects.set(key, setTimeout(() => effects.delete(key), duration));
    }

    private fighter(
        key: string,
        name: string,
        vitals: FighterVitals,
        combat: { attackCounter: number; attackDuration: number },
        index: number,
        formation: Formation,
        own: boolean
    ): Fighter {
        const y = FEET_Y - Math.floor(index / formation.perRow) * ROW_GAP;

        return {
            key,
            name,
            x: formation.originX + (index % formation.perRow) * formation.step,
            y,
            tagY: y - formation.tagOffset,
            health: vitals.health,
            maxHealth: vitals.maxHealth,
            mana: vitals.mana,
            maxMana: vitals.maxMana,
            stamina: vitals.stamina,
            maxStamina: vitals.maxStamina,
            attackPercent: combat.attackDuration > 0 ? Math.min(100, Math.round(combat.attackCounter / combat.attackDuration * 100)) : 0,
            attackCounter: combat.attackCounter,
            own,
        };
    }

    private showHealthChange(fighter: Fighter): void {
        const previous = this.lastHealth.get(fighter.key);
        this.lastHealth.set(fighter.key, fighter.health);

        if (previous === undefined) {
            return;
        }

        const change = fighter.health - previous;
        const heal = change > 0;
        const amount = Math.abs(change);
        if (amount < (heal ? MIN_VISIBLE_HEAL : MIN_VISIBLE_DAMAGE)) {
            return;
        }

        if (!heal) {
            this.trigger(this.hurt, fighter.key, HURT_ANIMATION_MS);
        }

        const popup: Popup = {
            id: this.nextPopupId++,
            text: `${heal ? '+' : '-'}${this.formatAmount(amount)}`,
            heal,
            x: fighter.x,
            y: fighter.tagY - POPUP_GAP,
        };

        this.popups = [...this.popups, popup];

        const timer = setTimeout(() => {
            this.popups = this.popups.filter(candidate => candidate.id !== popup.id);
            this.timers.delete(timer);
        }, POPUP_LIFETIME_MS);

        this.timers.add(timer);
    }

    private formatAmount(amount: number): string {
        return amount < 1 ? amount.toFixed(FRACTION_DIGITS) : `${Math.round(amount)}`;
    }
}
