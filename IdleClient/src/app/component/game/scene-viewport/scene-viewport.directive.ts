import { Directive, ElementRef, HostBinding, NgZone, OnDestroy, OnInit, inject } from "@angular/core";

export const SCENE_WIDTH = 1280;
export const SCENE_HEIGHT = 900;

/** How much of the scene width fits on screen relative to a fit-by-width: below 1 the camera zooms out and shows more scenery on the sides and at the top. */
export const SCENE_ZOOM = 0.75;

/**
 * Computes the `viewBox` of a scene `svg` (1280 x 900) from its size. The camera is pulled back by `SCENE_ZOOM`,
 * but never so far that it shows more than the scene height; the leftover sides fall outside 0..1280 and the
 * background fills them mirrored. The scene floor always stays aligned to the bottom, so point coordinates do not change.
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
