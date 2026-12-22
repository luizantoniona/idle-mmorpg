/** One slot of the belt: the consumable it points to (empty `item` when free) and the seconds left until it can be used again. */
export type CharacterBeltSlot = {
    item: string;
    name?: string;
    icon?: string;
    cooldown: number;
};

export type CharacterBelt = {
    cooldownSeconds: number;
    slots: CharacterBeltSlot[];
};
