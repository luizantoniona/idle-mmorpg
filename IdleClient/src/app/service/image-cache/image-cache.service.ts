import { Injectable } from '@angular/core';
import { HttpClient } from '@angular/common/http';
import { firstValueFrom } from 'rxjs';

import { ServerManager, StorageManager } from '../../manager/';

const IMAGE_CACHE_TTL_MS = 24 * 60 * 60 * 1000;
const IMAGE_CACHE_VERSION = 3;
const IMAGE_CACHE_ROOT = 'img-cache:';
const IMAGE_CACHE_PREFIX = `${IMAGE_CACHE_ROOT}v${IMAGE_CACHE_VERSION}:`;
const IMAGE_CACHE_INDEX_KEY = `img-cache-index:v${IMAGE_CACHE_VERSION}`;
const IMAGE_CACHE_MAX_CHARS = 3 * 1024 * 1024;

type CachedImage = {
    base64: string;
    timestamp: number;
};

type CacheIndexEntry = {
    chars: number;
    lastUsed: number;
};

type CacheIndex = Record<string, CacheIndexEntry>;

/** Loaded image together with its natural dimensions, in drawing units. */
export type SizedImage = {
    src: string;
    width: number;
    height: number;
};

@Injectable({ providedIn: 'root' })
export class ImageCacheService {

    constructor(
        private http: HttpClient,
        private server: ServerManager
    ) {
        this.removeLegacyEntries();
    }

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
        return `${IMAGE_CACHE_PREFIX}${baseUrl}:${path}`;
    }

    private isFresh(cached: CachedImage): boolean {
        return Date.now() - cached.timestamp < IMAGE_CACHE_TTL_MS;
    }

    private readIndex(): CacheIndex {
        return StorageManager.get<CacheIndex>(IMAGE_CACHE_INDEX_KEY) ?? {};
    }

    private writeIndex(index: CacheIndex): void {
        try {
            StorageManager.set<CacheIndex>(IMAGE_CACHE_INDEX_KEY, index);

        } catch (e) {
            console.warn("Image cache index could not be saved.");
        }
    }

    private removeLegacyEntries(): void {
        const legacyKeys: string[] = [];

        for (let position = 0; position < localStorage.length; position++) {
            const key = localStorage.key(position);

            if (key?.startsWith(IMAGE_CACHE_ROOT) && !key.startsWith(IMAGE_CACHE_PREFIX)) {
                legacyKeys.push(key);
            }
        }

        legacyKeys.forEach(key => StorageManager.remove(key));
    }

    private touch(key: string, base64: string): void {
        const index = this.readIndex();
        index[key] = { chars: base64.length, lastUsed: Date.now() };
        this.writeIndex(index);
    }

    private evictLeastRecentlyUsed(index: CacheIndex, keep: string): void {
        let total = Object.values(index).reduce((sum, entry) => sum + entry.chars, 0);

        const candidates = Object.keys(index)
            .filter(key => key !== keep)
            .sort((first, second) => index[first].lastUsed - index[second].lastUsed);

        for (const key of candidates) {
            if (total <= IMAGE_CACHE_MAX_CHARS) {
                return;
            }

            total -= index[key].chars;
            delete index[key];
            StorageManager.remove(key);
        }
    }

    private tryStore(key: string, base64: string): void {
        if (base64.length > IMAGE_CACHE_MAX_CHARS) {
            console.warn("Image is larger than the cache limit, skipping:", key);
            return;
        }

        const index = this.readIndex();
        index[key] = { chars: base64.length, lastUsed: Date.now() };
        this.evictLeastRecentlyUsed(index, key);

        try {
            StorageManager.set<CachedImage>(key, { base64, timestamp: Date.now() });

        } catch (e) {
            console.warn("Image cache is full, skipping:", key);
            delete index[key];
        }

        this.writeIndex(index);
    }

    private measure(src: string): Promise<{ width: number; height: number }> {
        return new Promise((resolve, reject) => {
            const image = new Image();
            image.onload = () => resolve({ width: image.naturalWidth, height: image.naturalHeight });
            image.onerror = () => reject(new Error("Falha ao medir imagem."));
            image.src = src;
        });
    }

    /**
     * Loads the image from the current server, using the local cache while it is
     * fresh. The cache is separate per server, expires in 24 hours and holds at
     * most 3 MB: beyond that, it removes the least used images.
     * @throws if there is no configured server or the request fails.
     */
    async loadImage(path: string): Promise<string> {
        const baseUrl = this.getBaseUrl();
        const key = this.cacheKey(baseUrl, path);

        const cached = StorageManager.get<CachedImage>(key);
        if (cached && this.isFresh(cached)) {
            this.touch(key, cached.base64);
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

    /**
     * Same as `loadImage`, but it also returns the natural width and height
     * (for SVG, the `width` and `height` attributes of the root).
     * @throws if the image fails to load or cannot be decoded.
     */
    async loadSizedImage(path: string): Promise<SizedImage> {
        const src = await this.loadImage(path);
        const size = await this.measure(src);

        return { src, ...size };
    }

    private blobToBase64(blob: Blob): Promise<string> {
        return new Promise(resolve => {
            const reader = new FileReader();
            reader.onloadend = () => resolve(reader.result as string);
            reader.readAsDataURL(blob);
        });
    }

    /**
     * Downloads the image from the current server without going through the cache.
     * @throws if there is no configured server or the request fails.
     */
    async loadImageBlob(path: string): Promise<Blob> {
        const url = this.imageUrl(this.getBaseUrl(), path);

        return await firstValueFrom(
            this.http.get(url, { responseType: 'blob' })
        );
    }
}
