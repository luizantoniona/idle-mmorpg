import { Component, Input } from "@angular/core";
import { DecimalPipe } from "@angular/common";

import { BarComponent, PanelComponent } from "../../../../component/ui";
import { HeroFigureComponent } from "../../../../component/game";

import { Character, CharacterEffect, CharacterSkill, Item } from "../../../../model";

type EquippedItem = {
    slot: string;
    item: Item;
};

type EquipmentKey = "helmet" | "armor" | "leg" | "boot" | "weapon" | "offhand" | "amulet" | "ring";

const EQUIPMENT_SLOTS: { key: EquipmentKey; label: string }[] = [
    { key: "helmet", label: "Helmet" },
    { key: "armor", label: "Armor" },
    { key: "leg", label: "Legs" },
    { key: "boot", label: "Boots" },
    { key: "weapon", label: "Weapon" },
    { key: "offhand", label: "Offhand" },
    { key: "amulet", label: "Amulet" },
    { key: "ring", label: "Ring" },
];

/** Everything about the character in one screen: identity, vitals, combat numbers and what modifies them. */
@Component({
    selector: "app-hero-panel",
    templateUrl: "./hero.panel.html",
    styleUrls: ["./hero.panel.scss"],
    imports: [
        BarComponent,
        DecimalPipe,
        HeroFigureComponent,
        PanelComponent,
    ],
})

export class HeroPanel {
    @Input() character!: Character;

    get equipped(): EquippedItem[] {
        const equipment = this.character?.equipment;

        return EQUIPMENT_SLOTS
            .map(slot => ({ slot: slot.label, item: equipment?.[slot.key] }))
            .filter((entry): entry is EquippedItem => !!entry.item?.id);
    }

    get boostedSkills(): CharacterSkill[] {
        return (this.character?.skills ?? []).filter(skill => skill.bonusLevel > 0);
    }

    get effects(): CharacterEffect[] {
        return this.character?.effects ?? [];
    }

    get totalAttack(): number {
        return this.character.combat.attack + this.character.combat.attackBonus;
    }

    get totalDefense(): number {
        return this.character.combat.defense + this.character.combat.defenseBonus;
    }

    skillName(type: string): string {
        return this.character.skills.find(skill => skill.type === type)?.skill.name ?? type;
    }

    effectParts(effect: CharacterEffect): string[] {
        return [
            effect.health > 0 ? `${effect.health} health` : "",
            effect.mana > 0 ? `${effect.mana} mana` : "",
            effect.stamina > 0 ? `${effect.stamina} stamina` : "",
        ].filter(part => part);
    }
}
