import { Component, EventEmitter, Input, OnChanges, Output } from "@angular/core";

import { ButtonComponent } from "../../ui";

import { CharacterSkillTree, SkillNode, SkillNodeEffect } from "../../../model";

import { MapCamera, ZOOM_STEP } from "../pan-zoom/map-camera";
import { PanZoomDirective } from "../pan-zoom/pan-zoom.directive";

import { GraphEdge, GraphNode, SkillGraph, layoutSkillTree } from "./skill-tree-layout";

export type SkillNodeState = "maxed" | "available" | "locked";

const NODE_RADIUS = 26;
const GLYPH_SIZE = 24;
const GLYPH_SCALE = 0.85;
const HEX_POINTS = Array.from({ length: 6 }, (_, corner) => {
    const angle = Math.PI / 6 + corner * Math.PI / 3;

    return `${(NODE_RADIUS * Math.cos(angle)).toFixed(2)},${(NODE_RADIUS * Math.sin(angle)).toFixed(2)}`;
}).join(" ");

const GLYPHS: Record<SkillNodeEffect, string> = {
    ATTACK_BONUS: "M19 5 L9 15 M6.5 12.5 L11.5 17.5 M8.5 15.5 L5 19 M17 5 H19 V7",
    DEFENSE_BONUS: "M12 3 L20 6 V12 Q20 18 12 21 Q4 18 4 12 V6 Z",
    SPELL: "M12 3 L14 10 L21 12 L14 14 L12 21 L10 14 L3 12 L10 10 Z",
};

/**
 * Tree of one skill drawn as a graph: a node per skill node, a line per requirement, one column per branch (see
 * `layoutSkillTree`), pannable and zoomable. Clicking a node selects it and shows its details with a buy button;
 * the component only draws and emits the chosen node. The server does the actual purchase, and the rules here only
 * explain to the player why a node is still locked.
 */
@Component({
    selector: "app-skill-tree",
    templateUrl: "./skill-tree.component.html",
    styleUrls: ["./skill-tree.component.scss"],
    imports: [
        ButtonComponent,
        PanZoomDirective,
    ],
})

export class SkillTreeComponent implements OnChanges {
    /** Tree, ranks and points of the displayed skill; without it the component draws nothing. */
    @Input() entry: CharacterSkillTree | null = null;

    /** Id of the node the player asked to buy (one more rank). */
    @Output() nodeBuy = new EventEmitter<string>();

    readonly camera = new MapCamera();
    readonly nodeRadius = NODE_RADIUS;
    readonly hexPoints = HEX_POINTS;
    readonly glyphTransform = `translate(${-GLYPH_SIZE * GLYPH_SCALE / 2} ${-GLYPH_SIZE * GLYPH_SCALE / 2}) scale(${GLYPH_SCALE})`;

    graph: SkillGraph | null = null;
    selectedId: string | null = null;

    private shownSkill: string | null = null;

    ngOnChanges(): void {
        if (!this.entry) {
            this.graph = null;
            return;
        }

        if (this.entry.skill !== this.shownSkill) {
            this.shownSkill = this.entry.skill;
            this.selectedId = null;
        }

        this.graph = layoutSkillTree(this.entry.tree);
        this.camera.setBounds(this.graph.bounds);
    }

    get selectedNode(): SkillNode | null {
        return this.graph?.nodes.find(item => item.node.id === this.selectedId)?.node ?? null;
    }

    zoomIn(): void {
        this.camera.zoomBy(ZOOM_STEP);
    }

    zoomOut(): void {
        this.camera.zoomBy(1 / ZOOM_STEP);
    }

    fit(): void {
        this.camera.fit();
    }

    select(item: GraphNode): void {
        this.selectedId = this.selectedId === item.node.id ? null : item.node.id;
    }

    glyph(node: SkillNode): string {
        return GLYPHS[node.effect];
    }

    isLit(edge: GraphEdge): boolean {
        return this.rank(edge.from.node) >= edge.requirement.rank;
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
