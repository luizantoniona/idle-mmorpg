import { Injectable, inject } from "@angular/core";
import { DomSanitizer, SafeHtml } from "@angular/platform-browser";

import { ImageCacheService } from "../image-cache/image-cache.service";

const ALLOWED_ELEMENTS = new Set(["g", "path", "circle", "ellipse", "rect", "line", "polygon", "polyline"]);

const ALLOWED_ATTRIBUTES = new Set([
    "d", "cx", "cy", "r", "rx", "ry", "x", "y", "x1", "y1", "x2", "y2", "width", "height", "points", "transform",
    "fill", "fill-opacity", "fill-rule", "stroke", "stroke-width", "stroke-linecap", "stroke-linejoin", "stroke-opacity", "opacity",
]);

const TINTABLE_ATTRIBUTES: Record<string, string> = {
    "data-fill": "fill",
    "data-stroke": "stroke",
};

const TINTS = new Set(["skin", "hair", "eye"]);
const SHADE_SUFFIX = "-shade";
const SHADE_PERCENT = 78;

const SAFE_VALUE = /^[#\w\s.,()+-]*$/;
const FORBIDDEN_VALUE = /url|expression|script/i;

/**
 * Loads the SVG art of appearance layers from the server and keeps it as markup that is safe to inline.
 * The art comes from whichever server the player connected to, so it is never injected as received:
 * only drawing elements and attributes are kept, and `data-fill`/`data-stroke` (`skin`, `skin-shade`,
 * `hair`, `hair-shade`, `eye`) become the CSS variables `--appearance-skin`, `--appearance-hair` and
 * `--appearance-eye`, which the figure sets; that is how a layer is tinted.
 */
@Injectable({
    providedIn: "root",
})

export class AppearanceArtService {
    private imageCache = inject(ImageCacheService);
    private sanitizer = inject(DomSanitizer);

    private arts = new Map<string, SafeHtml>();
    private loading = new Map<string, Promise<void>>();

    /** Markup of a loaded layer, or `undefined` while it is not loaded (or failed to load). */
    art(idImage: string | undefined): SafeHtml | undefined {
        return idImage ? this.arts.get(idImage) : undefined;
    }

    /** Loads the given layer images; repeated calls share the same requests and a failed one may be tried again. */
    async load(idImages: string[]): Promise<void> {
        await Promise.all(idImages.map(idImage => this.loadOne(idImage)));
    }

    private loadOne(idImage: string): Promise<void> {
        if (this.arts.has(idImage)) {
            return Promise.resolve();
        }

        let pending = this.loading.get(idImage);

        if (!pending) {
            pending = this.fetchArt(idImage);
            this.loading.set(idImage, pending);
        }

        return pending;
    }

    private async fetchArt(idImage: string): Promise<void> {
        try {
            const source = await this.imageCache.loadImage(idImage);
            const text = await (await fetch(source)).text();
            const markup = this.sanitize(text);

            if (markup === null) {
                console.error("Appearance art rejected:", idImage);
                return;
            }

            this.arts.set(idImage, this.sanitizer.bypassSecurityTrustHtml(markup));

        } catch (err) {
            console.error("Appearance art load failed:", idImage, err);

        } finally {
            this.loading.delete(idImage);
        }
    }

    private sanitize(text: string): string | null {
        const document = new DOMParser().parseFromString(text, "image/svg+xml");
        const root = document.documentElement;

        if (root.localName !== "svg" || document.querySelector("parsererror")) {
            return null;
        }

        return Array.from(root.children).map(child => this.serialize(child)).join("");
    }

    private serialize(element: Element): string {
        const tag = element.localName;

        if (!ALLOWED_ELEMENTS.has(tag)) {
            return "";
        }

        const children = Array.from(element.children).map(child => this.serialize(child)).join("");

        return `<${tag}${this.serializeAttributes(element)}>${children}</${tag}>`;
    }

    private serializeAttributes(element: Element): string {
        const attributes: string[] = [];
        const tints: string[] = [];

        for (const attribute of Array.from(element.attributes)) {
            const tintedProperty = TINTABLE_ATTRIBUTES[attribute.name];

            if (tintedProperty) {
                const color = this.tintColor(attribute.value);

                if (color) {
                    tints.push(`${tintedProperty}:${color}`);
                }

            } else if (ALLOWED_ATTRIBUTES.has(attribute.name) && this.isSafeValue(attribute.value)) {
                attributes.push(`${attribute.name}="${attribute.value}"`);
            }
        }

        if (tints.length > 0) {
            attributes.push(`style="${tints.join(";")}"`);
        }

        return attributes.length > 0 ? ` ${attributes.join(" ")}` : "";
    }

    private isSafeValue(value: string): boolean {
        return SAFE_VALUE.test(value) && !FORBIDDEN_VALUE.test(value);
    }

    private tintColor(tint: string): string | null {
        const shaded = tint.endsWith(SHADE_SUFFIX);
        const base = shaded ? tint.slice(0, -SHADE_SUFFIX.length) : tint;

        if (!TINTS.has(base)) {
            return null;
        }

        const color = `var(--appearance-${base})`;

        return shaded ? `color-mix(in srgb, ${color} ${SHADE_PERCENT}%, #000)` : color;
    }
}
