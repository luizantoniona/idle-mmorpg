import { Component, EventEmitter, Input, Output } from "@angular/core";

import { TooltipComponent } from "../../ui";

import { CharacterSkillTree, SkillBranch, SkillNode } from "../../../model";

export type SkillNodeState = "maxed" | "available" | "locked";

/**
 * Tree of one skill: one block per branch, one card per node. It only draws and emits the chosen node;
 * the server does the actual purchase, and the rules here only explain to the player
 * why a node is still locked.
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
    /** Tree, ranks and points of the displayed skill; without it the component draws nothing. */
    @Input() entry: CharacterSkillTree | null = null;

    /** Id of the node the player asked to buy (one more rank). */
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
