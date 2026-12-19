import { Component, OnInit, inject } from "@angular/core";
import { CommonModule } from "@angular/common";
import { Router } from "@angular/router";

import { ButtonComponent, LoadingComponent, PanelComponent, TabsComponent } from "../../component/ui";
import type { TabItem } from "../../component/ui";

import { CharacterActionsComponent } from "./component/character-actions/character-actions.component";
import { CharacterFormComponent } from "./component/character-form/character-form.component";
import { CharacterListComponent } from "./component/character-list/character-list.component";

import { Character } from "../../model";

import { APIService, AuthService } from "../../service/";

const TAB_CHARACTERS = "characters";
const TAB_CREATE = "create";

const TABS: TabItem[] = [
    { id: TAB_CHARACTERS, label: "Characters" },
    { id: TAB_CREATE, label: "New character" },
];

@Component({
    selector: "app-account-page",
    templateUrl: "./account.page.html",
    styleUrls: ["./account.page.scss"],
    imports: [
        CommonModule,
        ButtonComponent,
        LoadingComponent,
        PanelComponent,
        TabsComponent,
        CharacterActionsComponent,
        CharacterFormComponent,
        CharacterListComponent,
    ],
})

export class AccountPage implements OnInit {
    private router = inject(Router);
    private apiService = inject(APIService);
    private authService = inject(AuthService);

    readonly tabs = TABS;
    readonly tabCharacters = TAB_CHARACTERS;

    characters: Character[] = [];
    selectedId: number | null = null;
    tab = TAB_CHARACTERS;
    loading = true;
    error: string | null = null;

    async ngOnInit(): Promise<void> {
        await this.loadCharacters();
        this.tab = this.characters.length || this.error ? TAB_CHARACTERS : TAB_CREATE;
    }

    get selectedCharacter(): Character | undefined {
        return this.characters.find(character => character.idCharacter === this.selectedId);
    }

    async onCharacterCreated(): Promise<void> {
        await this.loadCharacters();
        this.tab = TAB_CHARACTERS;
    }

    async onCharacterDeleted(): Promise<void> {
        this.selectedId = null;
        await this.loadCharacters();

        if (!this.characters.length && !this.error) {
            this.tab = TAB_CREATE;
        }
    }

    async logout(): Promise<void> {
        try {
            const logoutResponse = await this.apiService.postNoData<any>('/logout');

            this.authService.logout();

        } catch (err: any) {
            console.error('Logout failed:', err);
            this.error = err.message || 'Logout failed.';
        }

        this.router.navigate(['/']);
    }

    getUsername(): string | null {
        return this.authService.getUsername();
    }

    getSessionId(): string | null {
        return this.authService.getSessionId();
    }

    handleStartGame(character: Character): void {
        localStorage.setItem('selectedCharacter', JSON.stringify(character));
        this.router.navigate(['/game'], { state: { character } });
    }

    private async loadCharacters(): Promise<void> {
        this.loading = true;

        try {
            const res = await this.apiService.getData<{ characters: Character[] }>('/characters');
            this.characters = res.characters ?? [];
            this.error = null;

        } catch (err: any) {
            console.error('Failed to fetch characters:', err);
            this.error = err?.message || 'Unknown error';

        } finally {
            this.loading = false;
        }
    }
}
