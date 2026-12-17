import { Injectable } from '@angular/core';
import { HttpClient } from '@angular/common/http';
import { firstValueFrom } from 'rxjs';

import { ServerManager, StorageManager } from '../../manager/';

const IMAGE_CACHE_TTL_MS = 24 * 60 * 60 * 1000;
const IMAGE_CACHE_VERSION = 2;

type CachedImage = {
    base64: string;
    timestamp: number;
};

@Injectable({ providedIn: 'root' })
export class ImageCacheService {

    constructor(
        private http: HttpClient,
        private server: ServerManager
    ) { }

    private getBaseUrl(): string {
        const serverData = this.server.get();
        if (!serverData) {
            throw new Error("Server not configured.");
        }

        return serverData.baseUrl;
    }

    private imageUrl(baseUrl: string, path: string): string {
        return `${baseUrl}/image/${encodeURIComponent(path)}`;
    }

    private cacheKey(baseUrl: string, path: string): string {
        return `img-cache:v${IMAGE_CACHE_VERSION}:${baseUrl}:${path}`;
    }

    private isFresh(cached: CachedImage): boolean {
        return Date.now() - cached.timestamp < IMAGE_CACHE_TTL_MS;
    }

    private tryStore(key: string, base64: string): void {
        try {
            StorageManager.set<CachedImage>(key, { base64, timestamp: Date.now() });

        } catch (e) {
            console.warn("Image cache is full, skipping:", key);
        }
    }

    /**
     * Carrega a imagem do servidor atual, usando o cache local enquanto ele for
     * recente. O cache é separado por servidor e expira em 24 horas.
     * @throws se não houver servidor configurado ou a requisição falhar.
     */
    async loadImage(path: string): Promise<string> {
        const baseUrl = this.getBaseUrl();
        const key = this.cacheKey(baseUrl, path);

        const cached = StorageManager.get<CachedImage>(key);
        if (cached && this.isFresh(cached)) {
            return cached.base64;
        }

        let blob: Blob;
        try {
            blob = await firstValueFrom(this.http.get(this.imageUrl(baseUrl, path), { responseType: 'blob' }));

        } catch (e) {
            console.error("Erro ao carregar imagem:", e);
            throw new Error("Falha ao carregar imagem do servidor.");
        }

        const base64 = await this.blobToBase64(blob);

        this.tryStore(key, base64);

        return base64;
    }

    private blobToBase64(blob: Blob): Promise<string> {
        return new Promise(resolve => {
            const reader = new FileReader();
            reader.onloadend = () => resolve(reader.result as string);
            reader.readAsDataURL(blob);
        });
    }

    /**
     * Baixa a imagem do servidor atual sem passar pelo cache.
     * @throws se não houver servidor configurado ou a requisição falhar.
     */
    async loadImageBlob(path: string): Promise<Blob> {
        const url = this.imageUrl(this.getBaseUrl(), path);

        return await firstValueFrom(
            this.http.get(url, { responseType: 'blob' })
        );
    }
}
