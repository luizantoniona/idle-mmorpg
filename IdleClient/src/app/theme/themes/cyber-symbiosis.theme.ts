import { Theme } from "../theme.model";

/** Cyberpunk + solarpunk: ardósia esverdeada, âmbar, ciano-neon e verde bioluminescente. */
export const CYBER_SYMBIOSIS_THEME: Theme = {
    id: "cyber-symbiosis",
    name: "Cyber-Symbiosis",
    tokens: {
        "color-bg": "#10171a",
        "color-surface": "#1a2428",
        "color-surface-raised": "#243238",
        "color-surface-sunken": "#0b1013",
        "color-border": "#6b5532",
        "color-overlay": "rgba(5, 9, 11, 0.7)",

        "color-text": "#e8efe6",
        "color-text-muted": "#93a39a",

        "color-accent": "#00f0ff",
        "color-action": "#d4af37",
        "color-on-action": "#1a1608",
        "color-action-disabled": "#5b5230",

        "color-positive": "#6be26f",
        "color-negative": "#ff4d5e",
        "color-warning": "#f2c14e",
        "color-info": "#00f0ff",

        "color-health": "#ff4d5e",
        "color-mana": "#00c8e0",
        "color-stamina": "#5fd35f",
        "color-experience": "#d4af37",
        "color-skill": "#b36bff",

        "box-shadow": "0 2px 10px rgba(0, 0, 0, 0.55)",
        "glow": "0 0 12px rgba(0, 240, 255, 0.35)",
        "border-radius": "10px",
        "font-body": "\"Segoe UI\", system-ui, sans-serif",
        "font-display": "\"Bahnschrift\", \"Segoe UI\", system-ui, sans-serif",
    },
};
