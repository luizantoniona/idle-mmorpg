import { SkillBranch, SkillNode, SkillNodeRequirement, SkillTree } from "../../../model";

import { MapRect } from "../pan-zoom/map-camera";

export type GraphNode = {
    node: SkillNode;
    x: number;
    y: number;
};

export type GraphEdge = {
    from: GraphNode;
    to: GraphNode;
    requirement: SkillNodeRequirement;
};

export type GraphBranch = {
    branch: SkillBranch;
    x: number;
    width: number;
};

export type SkillGraph = {
    nodes: GraphNode[];
    edges: GraphEdge[];
    branches: GraphBranch[];
    bounds: MapRect;
    height: number;
};

export const COLUMN_WIDTH = 130;
export const ROW_HEIGHT = 130;
export const BRANCH_GAP = 24;
export const TITLE_Y = 20;
export const FIRST_ROW_Y = 84;

const BOTTOM_ROOM = 80;
const BOUNDS_PADDING = 24;
const MIN_BOUNDS_WIDTH = 520;
const MIN_BOUNDS_HEIGHT = 300;

/**
 * Lays a skill tree out as a graph, with no positions in the data: a node sits in the row given by the longest chain of
 * `requires` above it, and each branch is a column, wide enough for its fullest row. Nodes of a row keep the order of the file.
 */
export function layoutSkillTree(tree: SkillTree): SkillGraph {
    const depths = depthsOf(tree.nodes);
    const placed = new Map<string, GraphNode>();
    const branches: GraphBranch[] = [];
    let cursor = 0;
    let deepest = 0;

    for (const branch of tree.branches) {
        const rows = rowsOf(tree.nodes.filter(node => node.branch === branch.id), depths);
        const width = Math.max(1, ...Array.from(rows.values()).map(row => row.length)) * COLUMN_WIDTH;

        rows.forEach((row, depth) => {
            row.forEach((node, index) => {
                const x = cursor + width / 2 + (index - (row.length - 1) / 2) * COLUMN_WIDTH;

                placed.set(node.id, { node, x, y: FIRST_ROW_Y + depth * ROW_HEIGHT });
                deepest = Math.max(deepest, depth);
            });
        });

        branches.push({ branch, x: cursor, width });
        cursor += width + BRANCH_GAP;
    }

    const contentWidth = Math.max(0, cursor - BRANCH_GAP);
    const contentHeight = FIRST_ROW_Y + deepest * ROW_HEIGHT + BOTTOM_ROOM;

    return {
        nodes: Array.from(placed.values()),
        edges: edgesOf(placed),
        branches,
        bounds: boundsAround(contentWidth, contentHeight),
        height: contentHeight,
    };
}

function depthsOf(nodes: SkillNode[]): Map<string, number> {
    const byId = new Map(nodes.map(node => [node.id, node]));
    const depths = new Map<string, number>();

    const depthOf = (node: SkillNode, trail: Set<string>): number => {
        const known = depths.get(node.id);

        if (known !== undefined) {
            return known;
        }

        if (trail.has(node.id)) {
            return 0;
        }

        trail.add(node.id);

        const parents = node.requires.map(requirement => byId.get(requirement.node)).filter((parent): parent is SkillNode => !!parent);
        const depth = parents.length ? 1 + Math.max(...parents.map(parent => depthOf(parent, trail))) : 0;

        trail.delete(node.id);
        depths.set(node.id, depth);

        return depth;
    };

    nodes.forEach(node => depthOf(node, new Set()));

    return depths;
}

function rowsOf(nodes: SkillNode[], depths: Map<string, number>): Map<number, SkillNode[]> {
    const rows = new Map<number, SkillNode[]>();

    for (const node of nodes) {
        const depth = depths.get(node.id) ?? 0;

        rows.set(depth, [...(rows.get(depth) ?? []), node]);
    }

    return rows;
}

function edgesOf(placed: Map<string, GraphNode>): GraphEdge[] {
    const edges: GraphEdge[] = [];

    for (const to of placed.values()) {
        for (const requirement of to.node.requires) {
            const from = placed.get(requirement.node);

            if (from) {
                edges.push({ from, to, requirement });
            }
        }
    }

    return edges;
}

function boundsAround(contentWidth: number, contentHeight: number): MapRect {
    const width = Math.max(contentWidth + 2 * BOUNDS_PADDING, MIN_BOUNDS_WIDTH);
    const height = Math.max(contentHeight + 2 * BOUNDS_PADDING, MIN_BOUNDS_HEIGHT);

    return { x: (contentWidth - width) / 2, y: (contentHeight - height) / 2, width, height };
}
