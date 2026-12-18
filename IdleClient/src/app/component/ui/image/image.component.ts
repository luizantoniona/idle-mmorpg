import { Component, Input, OnChanges, OnDestroy, OnInit, SimpleChanges } from "@angular/core";
import { Subscription } from "rxjs";

import { ImageCacheService, ServerService } from "../../../service";

@Component({
    selector: "app-image",
    templateUrl: "./image.component.html",
    styleUrls: ["./image.component.scss"]
})

/** Carrega a imagem do servidor pelo id em `src` e a recarrega quando o `src` muda com o elemento reaproveitado. */
export class ImageComponent implements OnInit, OnChanges, OnDestroy {

    @Input() src!: string;
    @Input() alt = '';
    @Input() width: string | null = null;
    @Input() height: string | null = null;

    loading = false;
    error = false;
    dataUrl: string | null = null;

    private loadId = 0;
    private serverReady = false;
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
            this.serverService.server$.subscribe(server => {
                this.serverReady = !!server;
                server ? this.load() : this.reset();
            })
        );
    }

    ngOnChanges(changes: SimpleChanges): void {
        const change = changes['src'];

        if (!change || change.firstChange || !this.serverReady) {
            return;
        }

        if (!this.src) {
            this.reset();
            this.error = true;
            return;
        }

        this.load();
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
        this.dataUrl = null;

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
