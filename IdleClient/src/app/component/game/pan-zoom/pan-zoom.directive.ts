import { Directive, Input } from "@angular/core";

import { MapCamera, MapPoint, ZOOM_STEP } from "./map-camera";

const DRAG_THRESHOLD_PX = 4;

type Drag = {
    x: number;
    y: number;
    moved: boolean;
};

/**
 * Makes an `<svg>` pannable and zoomable through a `MapCamera`: it binds the `viewBox`, zooms on the wheel
 * (around the cursor) and pans by dragging. Use `exportAs` (`#panZoom="panZoom"`) and `dragged` to ignore the click
 * a drag would otherwise end with on a child element.
 */
@Directive({
    selector: "svg[appPanZoom]",
    exportAs: "panZoom",
    host: {
        "[attr.viewBox]": "camera.viewBox",
        "[style.touch-action]": "'none'",
        "(wheel)": "onWheel($event)",
        "(pointerdown)": "onPointerDown($event)",
        "(pointermove)": "onPointerMove($event)",
        "(pointerup)": "onPointerUp()",
        "(pointercancel)": "onPointerUp()",
    },
})

export class PanZoomDirective {
    @Input("appPanZoom") camera!: MapCamera;

    private drag: Drag | null = null;
    private suppressClick = false;

    /** True from the moment a press became a pan until the next press; a click in that window is the end of the drag. */
    get dragged(): boolean {
        return this.suppressClick;
    }

    onWheel(event: WheelEvent): void {
        event.preventDefault();

        const anchor = this.mapPoint(event.currentTarget as SVGSVGElement, event.clientX, event.clientY);
        this.camera.zoomBy(event.deltaY < 0 ? ZOOM_STEP : 1 / ZOOM_STEP, anchor);
    }

    onPointerDown(event: PointerEvent): void {
        this.drag = { x: event.clientX, y: event.clientY, moved: false };
        this.suppressClick = false;
    }

    /** A press that moves more than a few pixels becomes a pan; the pointer is captured only then, so plain clicks reach the children. */
    onPointerMove(event: PointerEvent): void {
        const drag = this.drag;

        if (!drag) {
            return;
        }

        const dx = event.clientX - drag.x;
        const dy = event.clientY - drag.y;
        const svg = event.currentTarget as SVGSVGElement;

        if (!drag.moved) {
            if (Math.hypot(dx, dy) < DRAG_THRESHOLD_PX) {
                return;
            }

            drag.moved = true;
            this.suppressClick = true;
            svg.setPointerCapture(event.pointerId);
        }

        const unitsPerPixel = this.unitsPerPixel(svg);
        this.camera.panBy(-dx * unitsPerPixel, -dy * unitsPerPixel);
        drag.x = event.clientX;
        drag.y = event.clientY;
    }

    onPointerUp(): void {
        this.drag = null;
    }

    private mapPoint(svg: SVGSVGElement, clientX: number, clientY: number): MapPoint {
        const matrix = svg.getScreenCTM();

        if (!matrix) {
            const view = this.camera.view;

            return { x: view.x + view.width / 2, y: view.y + view.height / 2 };
        }

        const point = new DOMPoint(clientX, clientY).matrixTransform(matrix.inverse());

        return { x: point.x, y: point.y };
    }

    private unitsPerPixel(svg: SVGSVGElement): number {
        const rect = svg.getBoundingClientRect();
        const view = this.camera.view;

        return Math.max(view.width / rect.width, view.height / rect.height);
    }
}
