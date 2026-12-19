import type { Item } from "../item/item.model";
import type { HubCost } from "./world-map.model";

/** One thing a merchant sells at its unit price (already marked up). `amount` is the quantity left of an extra-stock item; without it the item is always available. */
export type MerchantStockEntry = {
    item: Omit<Item, "amount">;
    cost: HubCost;
    amount?: number;
};

/** What the server sends when a merchant is opened or traded with: its stock and the base-currency balance of the hub treasury, which limits what it can buy. */
export type Merchant = {
    hotspot: string;
    stock: MerchantStockEntry[];
    treasury: number;
};
