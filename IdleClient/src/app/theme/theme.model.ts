/**
 * Design tokens. Each name becomes a CSS variable (`--<name>`) on `:root`.
 * Component SCSS only uses these tokens, never fixed colors, fonts or radii;
 * a new theme is just an object that fills all of them (the compiler enforces it).
 */
export const THEME_TOKENS = [
    "color-bg",
    "color-surface",
    "color-surface-raised",
    "color-surface-sunken",
    "color-border",
    "color-overlay",

    "color-text",
    "color-text-muted",

    "color-accent",
    "color-action",
    "color-on-action",
    "color-action-disabled",

    "color-positive",
    "color-negative",
    "color-warning",
    "color-info",

    "color-health",
    "color-mana",
    "color-stamina",
    "color-experience",
    "color-skill",

    "box-shadow",
    "glow",
    "border-radius",
    "font-body",
    "font-display",
] as const;

export type ThemeTokenName = ( typeof THEME_TOKENS )[ number ];

export type Theme = {
    id: string;
    name: string;
    tokens: Record<ThemeTokenName, string>;
};

/** Player choices, persisted in `localStorage`. */
export type ThemeSettings = {
    themeId: string;
    /** `#rrggbb` color that replaces `color-action` and `color-accent`; `null` uses the theme's. */
    accent: string | null;
    reduceMotion: boolean;
};
