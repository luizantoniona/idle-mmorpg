import { Component, EventEmitter, Input, Output, inject } from "@angular/core";

import { ButtonComponent, ImageComponent, PanelComponent } from "../../../../component/ui";

import { Character, Currency, MerchantStockEntry } from "../../../../model";

import { CurrencyService } from "../../../../service";

/** Merchant window: lists what the merchant sells; the server charges and validates every purchase. */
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

export class ShopPanel {
    @Input() character!: Character;
    /** What the merchant sells, each entry with its unit price. */
    @Input() stock: MerchantStockEntry[] = [];
    /** Emits the id of the item the player wants to buy, one unit per click. */
    @Output() bought = new EventEmitter<string>();

    private currencyService = inject(CurrencyService);

    constructor() {
        this.currencyService.load();
    }

    currency(entry: MerchantStockEntry): Currency | undefined {
        return this.currencyService.find(entry.cost.type);
    }

    affordable(entry: MerchantStockEntry): boolean {
        return (this.character.wallet[entry.cost.type] ?? 0) >= entry.cost.amount;
    }
}
