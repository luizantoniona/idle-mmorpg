import { Component, Input, OnDestroy, OnInit } from "@angular/core";
import { Subscription } from "rxjs";

import { ImageCacheService, ServerService } from "../../../service";

@Component({
    selector: "app-image",
    templateUrl: "./image.component.html",
    styleUrls: ["./image.component.scss"]
})

export class ImageComponent implements OnInit, OnDestroy {

    @Input() src!: string;
    @Input() alt = '';
    @Input() width: string | null = null;
    @Input() height: string | null = null;

    loading = false;
    error = false;
    dataUrl: string | null = null;

    private loadId = 0;
    private subscription = new Subscription();

    constructor(
        private imageCache: ImageCacheService,
        private serverService: ServerService
    ) { }

    ngOnInit(): void {
        if (!this.src) {
            this.error = true;
            return;
        }

        this.subscription.add(
            this.serverService.server$.subscribe(server => server ? this.load() : this.reset())
        );
    }

    ngOnDestroy(): void {
        this.subscription.unsubscribe();
    }

    private reset(): void {
        this.loadId++;
        this.loading = false;
        this.error = false;
        this.dataUrl = null;
    }

    private async load(): Promise<void> {
        const currentLoad = ++this.loadId;

        this.loading = true;
        this.error = false;

        try {
            const dataUrl = await this.imageCache.loadImage(this.src);

            if (currentLoad === this.loadId) {
                this.dataUrl = dataUrl;
            }

        } catch (e) {
            console.error("Erro ao carregar imagem:", e);

            if (currentLoad === this.loadId) {
                this.error = true;
            }

        } finally {
            if (currentLoad === this.loadId) {
                this.loading = false;
            }
        }
    }
}
