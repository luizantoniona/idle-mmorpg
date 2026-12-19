export type MapRect = {
    x: number;
    y: number;
    width: number;
    height: number;
};

export type MapPoint = {
    x: number;
    y: number;
};

const MIN_ZOOM = 1;
const MAX_ZOOM = 4;

/** Zoom factor of one wheel notch or one press of a zoom button. */
export const ZOOM_STEP = 1.4;

/**
 * The visible window over the world map: a zoom (1 shows all of `bounds`) and a center, always kept inside `bounds`.
 * Pure geometry, so the panel only turns pointer events into `zoomBy` and `panBy` calls and binds `viewBox`.
 */
export class MapCamera {
    zoom = MIN_ZOOM;

    private bounds: MapRect = { x: 0, y: 0, width: 1, height: 1 };
    private center: MapPoint = { x: 0.5, y: 0.5 };

    /** Area the whole map occupies; the view is refitted when it changes. */
    setBounds(bounds: MapRect): void {
        const unchanged = bounds.x === this.bounds.x && bounds.y === this.bounds.y
            && bounds.width === this.bounds.width && bounds.height === this.bounds.height;

        if (unchanged) {
            return;
        }

        this.bounds = bounds;
        this.fit();
    }

    get view(): MapRect {
        const width = this.bounds.width / this.zoom;
        const height = this.bounds.height / this.zoom;

        return { x: this.center.x - width / 2, y: this.center.y - height / 2, width, height };
    }

    get viewBox(): string {
        const { x, y, width, height } = this.view;

        return `${x} ${y} ${width} ${height}`;
    }

    get canZoomIn(): boolean {
        return this.zoom < MAX_ZOOM;
    }

    get canZoomOut(): boolean {
        return this.zoom > MIN_ZOOM;
    }

    /** Multiplies the zoom by `factor`, keeping the map point `anchor` (default: the view center) where it is on screen. */
    zoomBy(factor: number, anchor: MapPoint = this.center): void {
        const zoom = Math.min(MAX_ZOOM, Math.max(MIN_ZOOM, this.zoom * factor));
        const ratio = this.zoom / zoom;

        this.center = {
            x: anchor.x - (anchor.x - this.center.x) * ratio,
            y: anchor.y - (anchor.y - this.center.y) * ratio,
        };
        this.zoom = zoom;
        this.clamp();
    }

    /** Moves the view by `dx`, `dy` in map units. */
    panBy(dx: number, dy: number): void {
        this.center = { x: this.center.x + dx, y: this.center.y + dy };
        this.clamp();
    }

    centerOn(point: MapPoint, zoom: number): void {
        this.zoom = Math.min(MAX_ZOOM, Math.max(MIN_ZOOM, zoom));
        this.center = { ...point };
        this.clamp();
    }

    fit(): void {
        this.zoom = MIN_ZOOM;
        this.center = { x: this.bounds.x + this.bounds.width / 2, y: this.bounds.y + this.bounds.height / 2 };
    }

    private clamp(): void {
        const { width, height } = this.view;

        this.center = {
            x: Math.min(this.bounds.x + this.bounds.width - width / 2, Math.max(this.bounds.x + width / 2, this.center.x)),
            y: Math.min(this.bounds.y + this.bounds.height - height / 2, Math.max(this.bounds.y + height / 2, this.center.y)),
        };
    }
}
