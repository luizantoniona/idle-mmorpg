import { Item } from "../item/item.model";

export type EquipmentSlot = {
    id: string;
    name: string;
    categories: string[];
};

/** Property of `CharacterEquipment` that holds the item of a slot; the slot id in lower case. */
export type EquipmentKey = "helmet" | "armor" | "leg" | "boot" | "weapon" | "offhand" | "amulet" | "ring";

export type CharacterEquipment = {
    slots: EquipmentSlot[];

    helmet: Item;
    armor: Item;
    leg: Item;
    boot: Item;

    weapon: Item;
    offhand: Item;

    amulet: Item;
    ring: Item;
};
