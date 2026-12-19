import { Component, EventEmitter, Input, OnChanges, Output, inject } from "@angular/core";

import { ButtonComponent, PanelComponent } from "../../../../component/ui";

import { Character } from "../../../../model";

import { APIService } from "../../../../service";

/** What can be done with the selected character: play it, or delete it after a confirmation. */
@Component({
    selector: "app-character-actions",
    templateUrl: "./character-actions.component.html",
    styleUrls: ["./character-actions.component.scss"],
    imports: [
        ButtonComponent,
        PanelComponent,
    ],
})

export class CharacterActionsComponent implements OnChanges {
    @Input() character!: Character;
    @Output() startGame = new EventEmitter<Character>();
    /** Emits once the server has deleted the character. */
    @Output() deleted = new EventEmitter<void>();

    confirmingDelete = false;
    error: string | null = null;

    private apiService = inject(APIService);

    ngOnChanges(): void {
        this.confirmingDelete = false;
        this.error = null;
    }

    requestDelete(): void {
        this.confirmingDelete = true;
    }

    cancelDelete(): void {
        this.confirmingDelete = false;
    }

    async confirmDelete(): Promise<void> {
        try {
            await this.apiService.postData<any>('/remove', {
                characterId: this.character.idCharacter,
            });

            this.deleted.emit();

        } catch (err: any) {
            console.error('Deletion failed:', err);
            this.error = err.message || 'Deletion failed.';
            this.confirmingDelete = false;
        }
    }
}
