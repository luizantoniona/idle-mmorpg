import { Directive, ElementRef, HostBinding, NgZone, OnDestroy, OnInit, inject } from "@angular/core";

export const SCENE_WIDTH = 1280;
export const SCENE_HEIGHT = 900;

/** Quanto da largura da cena cabe na tela em relação ao encaixe por largura: abaixo de 1 a câmera se afasta e mostra mais cenário nas laterais e no alto. */
export const SCENE_ZOOM = 0.75;

/**
 * Calcula o `viewBox` de um `svg` de cena (1280 x 900) a partir do tamanho dele. A câmera é afastada por `SCENE_ZOOM`,
 * mas nunca a ponto de mostrar mais que a altura da cena; as laterais que sobram ficam fora de 0..1280 e o fundo as
 * preenche espelhado. O chão da cena fica sempre alinhado à base, então as coordenadas dos pontos não mudam.
 */
@Directive({
    selector: "svg[appSceneViewport]",
})

export class SceneViewportDirective implements OnInit, OnDestroy {
    @HostBinding("attr.viewBox") viewBox = `0 0 ${SCENE_WIDTH} ${SCENE_HEIGHT}`;

    private element = inject<ElementRef<SVGSVGElement>>(ElementRef);
    private zone = inject(NgZone);
    private observer: ResizeObserver | null = null;

    ngOnInit(): void {
        this.observer = new ResizeObserver(([entry]) => {
            this.zone.run(() => this.update(entry.contentRect.width, entry.contentRect.height));
        });

        this.observer.observe(this.element.nativeElement);
    }

    ngOnDestroy(): void {
        this.observer?.disconnect();
    }

    private update(width: number, height: number): void {
        if (width <= 0 || height <= 0) {
            return;
        }

        const scale = Math.max(height / SCENE_HEIGHT, width / SCENE_WIDTH * SCENE_ZOOM);
        const viewWidth = width / scale;
        const viewHeight = height / scale;

        this.viewBox = `${(SCENE_WIDTH - viewWidth) / 2} ${SCENE_HEIGHT - viewHeight} ${viewWidth} ${viewHeight}`;
    }
}
