export { THEME_TOKENS } from "./theme.model";
export type { Theme, ThemeSettings, ThemeTokenName } from "./theme.model";
export { CLASSIC_DARK_THEME } from "./themes/classic-dark.theme";
export { CYBER_SYMBIOSIS_THEME } from "./themes/cyber-symbiosis.theme";

import { Theme } from "./theme.model";
import { CLASSIC_DARK_THEME } from "./themes/classic-dark.theme";
import { CYBER_SYMBIOSIS_THEME } from "./themes/cyber-symbiosis.theme";

/** Available themes; the first one is the default. */
export const THEMES: Theme[] = [ CYBER_SYMBIOSIS_THEME, CLASSIC_DARK_THEME ];
