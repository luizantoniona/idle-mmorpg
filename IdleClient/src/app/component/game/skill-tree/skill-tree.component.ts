import { Component, EventEmitter, Input, Output } from "@angular/core";

import { TooltipComponent } from "../../ui";

import { CharacterSkillTree, SkillBranch, SkillNode } from "../../../model";

export type SkillNodeState = "maxed" | "available" | "locked";

/**
 * Árvore de uma skill: um bloco por ramo, um cartão por nó. Só desenha e emite o nó escolhido;
 * quem compra de verdade é o servidor, e as regras daqui servem apenas para explicar ao jogador
 * por que um nó ainda está travado.
 */
@Component({
    selector: "app-skill-tree",
    templateUrl: "./skill-tree.component.html",
    styleUrls: ["./skill-tree.component.scss"],
    imports: [
        TooltipComponent,
    ],
})

export class SkillTreeComponent {
    /** Árvore, ranks e pontos da skill mostrada; sem ela o componente não desenha nada. */
    @Input() entry: CharacterSkillTree | null = null;

    /** Id do nó que o jogador pediu para comprar (mais um rank). */
    @Output() nodeBuy = new EventEmitter<string>();

    nodesOf(branch: SkillBranch): SkillNode[] {
        return this.entry?.tree.nodes.filter(node => node.branch === branch.id) ?? [];
    }

    rank(node: SkillNode): number {
        return this.entry?.ranks[node.id] ?? 0;
    }

    state(node: SkillNode): SkillNodeState {
        if (this.rank(node) >= node.maxRank) {
            return "maxed";
        }

        return this.lockReason(node) ? "locked" : "available";
    }

    hint(node: SkillNode): string {
        switch (this.state(node)) {
            case "maxed":
                return "Maxed";

            case "available":
                return `Spend ${node.cost} ${node.cost === 1 ? "point" : "points"}`;

            default:
                return this.lockReason(node);
        }
    }

    effectText(node: SkillNode): string {
        switch (node.effect) {
            case "ATTACK_BONUS":
                return `+${node.valuePerRank} attack per rank`;

            case "DEFENSE_BONUS":
                return `+${node.valuePerRank} defense per rank`;

            default:
                return `Teaches ${node.name}`;
        }
    }

    buy(node: SkillNode): void {
        if (this.state(node) === "available") {
            this.nodeBuy.emit(node.id);
        }
    }

    private lockReason(node: SkillNode): string {
        if (!this.entry) {
            return "";
        }

        if (this.entry.level < node.minSkillLevel) {
            return `Needs skill level ${node.minSkillLevel}`;
        }

        const missing = node.requires.find(requirement => (this.entry!.ranks[requirement.node] ?? 0) < requirement.rank);

        if (missing) {
            return `Needs ${this.nameOf(missing.node)} rank ${missing.rank}`;
        }

        return this.entry.points < node.cost ? `Needs ${node.cost} ${node.cost === 1 ? "point" : "points"}` : "";
    }

    private nameOf(idNode: string): string {
        return this.entry?.tree.nodes.find(node => node.id === idNode)?.name ?? idNode;
    }
}
