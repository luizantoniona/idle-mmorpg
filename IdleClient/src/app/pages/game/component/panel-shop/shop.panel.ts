import { Component, EventEmitter, Input, OnChanges, Output, inject } from "@angular/core";

import { ButtonComponent, ImageComponent, PanelComponent } from "../../../../component/ui";

import { Character, Currency, CurrencyType, Item, Merchant, MerchantStockEntry } from "../../../../model";

import { CurrencyService } from "../../../../service";

/**
 * Merchant window: what the merchant sells and what the player can sell to it. The server charges,
 * pays and validates every trade; the lists are computed when the inputs change.
 */
@Component({
    selector: "app-shop-panel",
    templateUrl: "./shop.panel.html",
    styleUrls: ["./shop.panel.scss"],
    imports: [
        ButtonComponent,
        ImageComponent,
        PanelComponent,
    ],
})

export class ShopPanel implements OnChanges {
    @Input() character!: Character;
    /** The merchant being traded with; null until the server answers. */
    @Input() merchant: Merchant | null = null;
    /** Image id of the shop banner, when the merchant's hotspot has its own art. */
    @Input() art: string | null = null;
    /** Emits the id of the item the player wants to buy, one unit per click. */
    @Output() bought = new EventEmitter<string>();
    /** Emits the id of the item the player wants to sell, one unit per click. */
    @Output() sold = new EventEmitter<string>();

    forSale: MerchantStockEntry[] = [];
    sellable: Item[] = [];
    treasury = 0;

    private currencyService = inject(CurrencyService);

    constructor() {
        this.currencyService.load();
    }

    get baseCurrency(): Currency | undefined {
        return this.currencyService.find(CurrencyType.BASE);
    }

    ngOnChanges(): void {
        this.forSale = this.merchant?.stock ?? [];
        this.treasury = this.merchant?.treasury ?? 0;

        const alwaysForSale = new Set(this.forSale.filter(entry => entry.amount === undefined).map(entry => entry.item.id));
        const items = this.character?.inventory?.items ?? [];

        this.sellable = this.merchant ? items.filter(item => item.price > 0 && !alwaysForSale.has(item.id)) : [];
    }

    currency(entry: MerchantStockEntry): Currency | undefined {
        return this.currencyService.find(entry.cost.type);
    }

    affordable(entry: MerchantStockEntry): boolean {
        return (this.character.wallet[entry.cost.type] ?? 0) >= entry.cost.amount;
    }

    buyable(item: Item): boolean {
        return this.treasury >= item.price;
    }
}
