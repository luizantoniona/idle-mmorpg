import { Injectable, inject } from "@angular/core";

import { AppearanceCatalog, AppearanceField, AppearanceOption } from "../../model";

import { APIService } from "../api/api.service";

/** Holds the server's appearance catalog, fetched only once, for whoever draws or edits the hero. */
@Injectable({
    providedIn: "root",
})

export class AppearanceService {
    catalog: AppearanceCatalog | null = null;

    private apiService = inject(APIService);
    private loading: Promise<void> | null = null;

    /** Fetches the catalog if it has not been fetched yet; repeated calls share the same request and a failure allows trying again. */
    load(): Promise<void> {
        this.loading ??= this.fetchCatalog();
        return this.loading;
    }

    /** Catalog option with the given id, or `undefined` if the catalog did not load or does not know the id. */
    option(field: AppearanceField, id: string | undefined): AppearanceOption | undefined {
        return this.catalog?.options[field].find(option => option.id === id);
    }

    private async fetchCatalog(): Promise<void> {
        try {
            this.catalog = await this.apiService.getData<AppearanceCatalog>('/appearance');

        } catch (err) {
            console.error('Appearance load failed:', err);
            this.loading = null;
        }
    }
}
