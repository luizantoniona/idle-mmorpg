import { Injectable } from "@angular/core";
import { BehaviorSubject } from "rxjs";

import { StorageManager } from "../";
import { THEMES, THEME_TOKENS, Theme, ThemeSettings } from "../../theme";

const STORAGE_KEY = "theme";
const HEX_COLOR = /^#[0-9a-fA-F]{6}$/;

@Injectable({
    providedIn: "root",
})

export class ThemeManager {
    // `themes` vem antes: load() usa a lista ao inicializar o subject.
    readonly themes: readonly Theme[] = THEMES;

    private readonly settingsSubject = new BehaviorSubject<ThemeSettings>( this.load() );
    readonly settings$ = this.settingsSubject.asObservable();

    get settings(): ThemeSettings {
        return this.settingsSubject.value;
    }

    get theme(): Theme {
        return this.find( this.settings.themeId );
    }

    /** Aplica o tema salvo; chamado uma vez no boot, antes da primeira renderização. */
    init(): void {
        this.apply( this.settings );
    }

    setTheme( themeId: string ): void {
        this.update( { ...this.settings, themeId: this.find( themeId ).id } );
    }

    /** `null` volta para a cor de destaque do tema. Cor fora de `#rrggbb` é ignorada. */
    setAccent( accent: string | null ): void {
        if ( accent !== null && !HEX_COLOR.test( accent ) ) {
            return;
        }

        this.update( { ...this.settings, accent } );
    }

    setReduceMotion( reduceMotion: boolean ): void {
        this.update( { ...this.settings, reduceMotion } );
    }

    reset(): void {
        StorageManager.remove( STORAGE_KEY );
        this.update( this.defaults(), false );
    }

    private update( settings: ThemeSettings, persist: boolean = true ): void {
        if ( persist ) {
            StorageManager.set( STORAGE_KEY, settings );
        }

        this.settingsSubject.next( settings );
        this.apply( settings );
    }

    private apply( settings: ThemeSettings ): void {
        const root = document.documentElement;
        const theme = this.find( settings.themeId );

        for ( const name of THEME_TOKENS ) {
            root.style.setProperty( `--${name}`, theme.tokens[ name ] );
        }

        if ( settings.accent ) {
            root.style.setProperty( "--color-action", settings.accent );
            root.style.setProperty( "--color-accent", settings.accent );
        }

        root.dataset[ "theme" ] = theme.id;
        root.dataset[ "reduceMotion" ] = String( settings.reduceMotion );
    }

    private find( themeId: string ): Theme {
        return this.themes.find( theme => theme.id === themeId ) ?? this.themes[ 0 ];
    }

    private defaults(): ThemeSettings {
        return {
            themeId: this.themes[ 0 ].id,
            accent: null,
            reduceMotion: window.matchMedia( "(prefers-reduced-motion: reduce)" ).matches,
        };
    }

    private load(): ThemeSettings {
        const saved = StorageManager.get<Partial<ThemeSettings>>( STORAGE_KEY );
        const defaults = this.defaults();

        return {
            themeId: this.find( saved?.themeId ?? defaults.themeId ).id,
            accent: saved?.accent && HEX_COLOR.test( saved.accent ) ? saved.accent : null,
            reduceMotion: saved?.reduceMotion ?? defaults.reduceMotion,
        };
    }
}
