import { CreatureArtLayer } from "./creature-art-layer.model";

export type CreatureArt = {
    viewBox: [number, number, number, number];
    layers: CreatureArtLayer[];
};
