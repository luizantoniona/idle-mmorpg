import { Theme } from "../theme.model";

/** Visual original do client, preservado como alternativa neutra. */
export const CLASSIC_DARK_THEME: Theme = {
    id: "classic-dark",
    name: "Classic Dark",
    tokens: {
        "color-bg": "#242424",
        "color-surface": "#2a2a2a",
        "color-surface-raised": "#242424",
        "color-surface-sunken": "#1a1a1a",
        "color-border": "#555555",
        "color-overlay": "rgba(0, 0, 0, 0.3)",

        "color-text": "#f0f0f0",
        "color-text-muted": "#aaaaaa",

        "color-accent": "#747bff",
        "color-action": "#8e51ff",
        "color-on-action": "#f0f0f0",
        "color-action-disabled": "#a5b4fc",

        "color-positive": "#4caf50",
        "color-negative": "#e53935",
        "color-warning": "#fdd835",
        "color-info": "#2196f3",

        "color-health": "#e53935",
        "color-mana": "#1e88e5",
        "color-stamina": "#4caf50",
        "color-experience": "#fdd835",
        "color-skill": "#8e51ff",

        "box-shadow": "0 2px 8px rgba(0, 0, 0, 0.5)",
        "glow": "0 0 0 transparent",
        "border-radius": "8px",
        "font-body": "system-ui",
        "font-display": "system-ui",
    },
};
