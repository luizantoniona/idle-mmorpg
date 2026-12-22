import { Component, EventEmitter, Input, OnChanges, Output, inject } from "@angular/core";

import { ButtonComponent, ImageComponent, PanelComponent } from "../../../../component/ui";

import { Character, EquipmentSlot, Item } from "../../../../model";

import { WebsocketService } from "../../../../service";

type Tone = "positive" | "negative" | "";

type Stat = {
    label: string;
    value: string;
    tone: Tone;
};

/**
 * What the player picked in the bag, with its numbers and the things to do with it: equip it (one button per
 * slot that takes its category), unequip it when it is on the character, use it, or put it on a belt slot.
 * The server validates every request; this panel only asks.
 */
@Component({
    selector: "app-item-detail-panel",
    templateUrl: "./item-detail.panel.html",
    styleUrls: ["./item-detail.panel.scss"],
    imports: [
        ButtonComponent,
        ImageComponent,
        PanelComponent,
    ],
})

export class ItemDetailPanel implements OnChanges {
    @Input() character!: Character;
    /** The picked item as the character has it now, or null when nothing (or an empty slot) is picked. */
    @Input() item: Item | null = null;
    /** Id of the equipment slot the item is in, or an empty string when it is in the bag (or nothing is picked). */
    @Input() slot = "";
    /** Emits after a request that moves the item between the bag and the equipment, so the pick can be dropped. */
    @Output() moved = new EventEmitter<void>();

    stats: Stat[] = [];
    equipSlots: EquipmentSlot[] = [];
    beltIndexes: number[] = [];
    slotName = "";

    private websocketService = inject(WebsocketService);

    ngOnChanges(): void {
        const slots = this.character?.equipment?.slots ?? [];

        this.slotName = slots.find(slot => slot.id === this.slot)?.name ?? "";
        this.stats = this.item?.id ? this.buildStats(this.item) : [];
        this.equipSlots = this.item?.id && !this.slot ? slots.filter(slot => slot.categories.includes(this.item!.category)) : [];
        this.beltIndexes = this.item?.usable && !this.slot ? (this.character?.belt?.slots ?? []).map((_, index) => index) : [];
    }

    equipLabel(slot: EquipmentSlot): string {
        return this.equipSlots.length > 1 ? `Equip: ${slot.name}` : "Equip";
    }

    isOnBelt(index: number): boolean {
        return this.character?.belt?.slots[index]?.item === this.item?.id;
    }

    equip(slot: EquipmentSlot): void {
        this.send({ type: "CHARACTER_ITEM_EQUIP", payload: { item: this.item!.id, slot: slot.id } });
        this.moved.emit();
    }

    unequip(): void {
        this.send({ type: "CHARACTER_ITEM_EQUIP", payload: { item: "", slot: this.slot } });
        this.moved.emit();
    }

    use(): void {
        this.send({ type: "CHARACTER_ITEM_USE", payload: { item: this.item!.id } });
    }

    putOnBelt(index: number): void {
        this.send({ type: "CHARACTER_BELT_SET", payload: { slot: index, item: this.item!.id } });
    }

    private send(message: object): void {
        this.websocketService.send(message);
    }

    private buildStats(item: Item): Stat[] {
        const stats: Stat[] = [];

        if (item.combat?.attack) {
            stats.push(this.signed("Attack", item.combat.attack, ""));
        }

        if (item.combat?.defense) {
            stats.push(this.signed("Defense", item.combat.defense, ""));
        }

        if (item.bonus?.type && item.bonus.value) {
            stats.push(this.signed(`${item.bonus.type} levels`, item.bonus.value, ""));
        }

        if (item.usable && item.effect) {
            stats.push(...this.effectStats(item));
        }

        stats.push({ label: "Value", value: `${item.price}`, tone: "" });

        return stats;
    }

    private effectStats(item: Item): Stat[] {
        const { health, mana, stamina, duration } = item.effect;
        const restored: [string, number][] = [["Health", health], ["Mana", mana], ["Stamina", stamina]];
        const stats = restored
            .filter(([, amount]) => amount)
            .map(([label, amount]) => this.signed(label, amount, "/s"));

        return stats.length ? [...stats, { label: "Lasts", value: `${duration}s`, tone: "" }] : [];
    }

    private signed(label: string, value: number, unit: string): Stat {
        return {
            label,
            value: `${value > 0 ? "+" : ""}${value}${unit}`,
            tone: value > 0 ? "positive" : "negative",
        };
    }
}
