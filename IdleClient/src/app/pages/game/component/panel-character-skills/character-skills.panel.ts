import { Component, Input, OnChanges, inject } from "@angular/core";
import { CommonModule } from "@angular/common";

import { BarComponent, PanelComponent } from "../../../../component/ui";
import { SkillTreeComponent } from "../../../../component/game";

import { Character, CharacterSkill, CharacterSkillTree } from "../../../../model";

import { WebsocketService } from "../../../../service";

const UNCATEGORIZED = "Uncategorized";

/** Lista as skills do personagem e mostra, ao lado, a árvore da skill escolhida, onde se gastam os pontos. */
@Component({
    selector: "app-character-skills-panel",
    templateUrl: "./character-skills.panel.html",
    styleUrls: ["./character-skills.panel.scss"],
    imports: [
        CommonModule,
        BarComponent,
        PanelComponent,
        SkillTreeComponent,
    ],
})

export class CharacterSkillsPanel implements OnChanges {
    @Input() character!: Character;

    /** Árvores recebidas do servidor (`CHARACTER_SKILL_TREES`), uma por skill que tem árvore. */
    @Input() trees: CharacterSkillTree[] = [];

    selectedType: string | null = null;

    private websocketService = inject(WebsocketService);

    ngOnChanges(): void {
        if (!this.selectedType || !this.character?.skills?.some(skill => skill.type === this.selectedType)) {
            this.selectedType = this.character?.skills?.find(skill => this.treeOf(skill.type))?.type ?? null;
        }
    }

    get selectedSkill(): CharacterSkill | null {
        return this.character?.skills?.find(skill => skill.type === this.selectedType) ?? null;
    }

    get selectedTree(): CharacterSkillTree | null {
        return this.selectedType ? this.treeOf(this.selectedType) ?? null : null;
    }

    treeOf(type: string): CharacterSkillTree | undefined {
        return this.trees.find(tree => tree.skill === type);
    }

    pointsOf(type: string): number {
        return this.treeOf(type)?.points ?? 0;
    }

    select(type: string): void {
        this.selectedType = type;
    }

    buyNode(idNode: string): void {
        if (this.selectedType) {
            this.websocketService.send({
                type: 'CHARACTER_SKILL_NODE_BUY',
                payload: { skill: this.selectedType, node: idNode },
            });
        }
    }

    getTooltip(characterSkill: CharacterSkill): string {
        return `${characterSkill.skill.description} (${characterSkill.experience} / ${characterSkill.experienceNextLevel} XP)`;
    }

    groupSkillsByCategory(skills: CharacterSkill[]): Map<string, CharacterSkill[]> {
        const groups = new Map<string, CharacterSkill[]>();

        for (const skill of skills) {
            const category = skill.skill.category || UNCATEGORIZED;
            if (!groups.has(category)) {
                groups.set(category, []);
            }
            groups.get(category)!.push(skill);
        }

        return groups;
    }
}
