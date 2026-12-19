import { Item } from "../item/item.model";

export type EquipmentSlot = {
    id: string;
    name: string;
    categories: string[];
};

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
