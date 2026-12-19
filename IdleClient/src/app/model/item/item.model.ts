import { ItemBonus } from "./item-bonus.model";
import { ItemCombat } from "./item-combat.model";
import { ItemEffect } from "./item-effect.model";

export type Item = {
    id: string;
    amount: number;
    type: string;
    category: string;
    usable: boolean;
    name: string;
    description: string;
    icon: string;
    price: number;
    bonus: ItemBonus;
    combat: ItemCombat;
    effect: ItemEffect;
};
