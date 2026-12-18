import { Injectable, inject } from "@angular/core";

import { AppearanceCatalog, AppearanceOption, CharacterAppearance } from "../../model";

import { APIService } from "../api/api.service";

/** Guarda o catálogo de aparência do servidor, buscado uma única vez, para quem desenha o herói. */
@Injectable({
    providedIn: "root",
})

export class AppearanceService {
    catalog: AppearanceCatalog | null = null;

    private apiService = inject(APIService);
    private loading: Promise<void> | null = null;

    /** Busca o catálogo se ainda não foi buscado; chamadas repetidas dividem a mesma requisição e uma falha permite tentar de novo. */
    load(): Promise<void> {
        this.loading ??= this.fetchCatalog();
        return this.loading;
    }

    /** Opção do catálogo com o id dado, ou `undefined` se o catálogo não carregou ou não conhece o id. */
    option(field: keyof CharacterAppearance, id: string | undefined): AppearanceOption | undefined {
        return this.catalog?.[field].find(option => option.id === id);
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
