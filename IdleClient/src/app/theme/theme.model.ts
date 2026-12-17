/**
 * Tokens de design. Cada nome vira uma variável CSS (`--<nome>`) no `:root`.
 * O SCSS dos componentes só usa estes tokens, nunca cor, fonte ou raio fixos;
 * um tema novo é só um objeto que preenche todos eles (o compilador cobra).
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

/** Escolhas do jogador, persistidas no `localStorage`. */
export type ThemeSettings = {
    themeId: string;
    /** Cor `#rrggbb` que substitui `color-action` e `color-accent`; `null` usa a do tema. */
    accent: string | null;
    reduceMotion: boolean;
};
