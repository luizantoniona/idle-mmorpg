import { Injectable, inject } from "@angular/core";

import { Currency } from "../../model";

import { APIService } from "../api/api.service";

/** Holds the server's currencies (name, symbol and icon), fetched only once, for whoever shows an amount of money. */
@Injectable({
    providedIn: "root",
})

export class CurrencyService {
    currencies: Currency[] = [];

    private apiService = inject(APIService);
    private loading: Promise<void> | null = null;

    /** Fetches the currencies if they have not been fetched yet; repeated calls share the same request and a failure allows trying again. */
    load(): Promise<void> {
        this.loading ??= this.fetchCurrencies();
        return this.loading;
    }

    /** Currency referenced by the given type (`BASE`, `PREMIUM`), or `undefined` if the currencies did not load or the reference is not a currency (an item id, for example). */
    find(reference: string): Currency | undefined {
        return this.currencies.find(currency => currency.type === reference);
    }

    private async fetchCurrencies(): Promise<void> {
        try {
            const response = await this.apiService.getData<{ currencies: Currency[] }>('/currencies');
            this.currencies = response.currencies;

        } catch (err) {
            console.error('Currencies load failed:', err);
            this.loading = null;
        }
    }
}
