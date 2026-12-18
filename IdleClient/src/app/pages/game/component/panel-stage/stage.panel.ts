import { Component, Input, inject } from "@angular/core";
import { CommonModule } from "@angular/common";

import { ButtonComponent, LoadingComponent } from "../../../../component/ui";

import { StorageManager } from "../../../../manager";

import { Character, Hub, Stage } from "../../../../model";
import { CharacterStageObjective } from "../../../../model/character/character-stage.model";

import { WebsocketService } from "../../../../service";

const COLLAPSED_STORAGE_KEY = "stagePanelCollapsed";

type TrailNode = {
    objective: CharacterStageObjective;
    /** Posição no trilho, de 0 a 1, pela soma acumulada das quantidades. */
    position: number;
    done: boolean;
};

const OBJECTIVE_LABELS: Record<string, string> = {
    KILL: "Defeat",
    COLLECT: "Deliver",
};

/**
 * Cartão do hub atual: nome, descrição, trilha do stage, objetivos e avanço de stage.
 * Pode ser recolhido: some só a descrição, e o botão de avanço fica visível apenas com o stage completo;
 * a escolha fica salva no navegador.
 */
@Component({
    selector: "app-stage-panel",
    templateUrl: "./stage.panel.html",
    styleUrls: ["./stage.panel.scss"],
    imports: [
        CommonModule,
        ButtonComponent,
        LoadingComponent,
    ],
})

export class StagePanel {
    @Input() character!: Character;
    @Input() stage!: Stage;
    @Input() hub: Hub | null = null;

    collapsed = StorageManager.get<boolean>(COLLAPSED_STORAGE_KEY) ?? false;

    private websocketService = inject(WebsocketService);

    get stageLevel(): number {
        return this.character?.stage?.stageLevel ?? this.stage?.level ?? 0;
    }

    get completed(): boolean {
        return !!this.character?.stage?.completed;
    }

    get objectives(): CharacterStageObjective[] {
        return this.character?.stage?.objectives ?? [];
    }

    /** Fração total concluída (0 a 1): soma do que foi feito sobre a soma do que se pede. */
    get progress(): number {
        const total = this.objectives.reduce((sum, o) => sum + o.stageAmount, 0);
        if (total === 0) {
            return this.completed ? 1 : 0;
        }

        const done = this.objectives.reduce((sum, o) => sum + Math.min(o.currentAmount, o.stageAmount), 0);
        return done / total;
    }

    get nodes(): TrailNode[] {
        const total = this.objectives.reduce((sum, o) => sum + o.stageAmount, 0);
        let accumulated = 0;

        return this.objectives.map(objective => {
            accumulated += objective.stageAmount;

            return {
                objective,
                position: total === 0 ? 1 : accumulated / total,
                done: objective.currentAmount >= objective.stageAmount,
            };
        });
    }

    objectiveLabel(objective: CharacterStageObjective): string {
        return OBJECTIVE_LABELS[objective.type] ?? objective.type;
    }

    onToggle() {
        this.collapsed = !this.collapsed;
        StorageManager.set(COLLAPSED_STORAGE_KEY, this.collapsed);
    }

    onNextStage() {
        this.websocketService.send({
            type: 'CHARACTER_STAGE_NEXT',
            payload: {},
        });
    }
}
