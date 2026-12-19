import type { Item } from "../item/item.model";
import type { HubCost } from "./world-map.model";

/** One thing a merchant sells: the item and its unit price, already marked up by the server. */
export type MerchantStockEntry = {
    item: Omit<Item, "amount">;
    cost: HubCost;
};
