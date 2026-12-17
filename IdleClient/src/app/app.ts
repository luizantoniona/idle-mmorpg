import { Component, signal, OnDestroy, OnInit } from "@angular/core";
import { RouterOutlet } from "@angular/router";
import { Subscription } from "rxjs";

import { ImageCacheService, ServerService } from "./service";

const FAVICON_PATH = 'icon.png';

@Component({
    selector: "app-root",
    templateUrl: "./app.html",
    styleUrl: "./app.scss",
    imports: [
        RouterOutlet
    ],
})
export class App implements OnInit, OnDestroy {
    protected readonly title = signal("iMMO");

    private faviconUrl: string | null = null;
    private subscription = new Subscription();

    constructor(
        private imageCache: ImageCacheService,
        private serverService: ServerService
    ) { }

    ngOnInit(): void {
        this.subscription.add(
            this.serverService.server$.subscribe(server => {
                if (server) {
                    this.setFavicon(FAVICON_PATH);
                }
            })
        );
    }

    ngOnDestroy(): void {
        this.subscription.unsubscribe();
        this.revokeFavicon();
    }

    private async setFavicon(path: string) {
        try {
            const blob = await this.imageCache.loadImageBlob(path);

            document.querySelectorAll("link[rel*='icon']").forEach(l => l.remove());
            this.revokeFavicon();

            this.faviconUrl = URL.createObjectURL(blob);

            const link = document.createElement("link");
            link.rel = "icon";
            link.type = "image/png";
            link.href = this.faviconUrl;

            document.head.appendChild(link);

        } catch (e) {
            console.error("Erro ao carregar favicon:", e);
        }
    }

    private revokeFavicon(): void {
        if (this.faviconUrl) {
            URL.revokeObjectURL(this.faviconUrl);
            this.faviconUrl = null;
        }
    }
}
