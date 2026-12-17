import { Component, Input, inject } from "@angular/core";
import { CommonModule } from "@angular/common";

import { ButtonComponent, LoadingComponent, PanelComponent } from "../../../../component/ui";

import { Character, Hub, Stage } from "../../../../model";
import { CharacterStageObjective } from "../../../../model/character/character-stage.model";

import { WebsocketService } from "../../../../service";

type TrailNode = {
    objective: CharacterStageObjective;
    /** Posição no trilho, de 0 a 1, pela soma acumulada das quantidades. */
    position: number;
    done: boolean;
};

// Faixa do trilho (em %) que o cenário reserva para o caminho; o resto é largada e farol.
const TRAIL_START = 6;
const TRAIL_SPAN = 80;

const OBJECTIVE_LABELS: Record<string, string> = {
    KILL: "Defeat",
    COLLECT: "Deliver",
};

@Component({
    selector: "app-stage-panel",
    templateUrl: "./stage.panel.html",
    styleUrls: ["./stage.panel.scss"],
    imports: [
        CommonModule,
        ButtonComponent,
        LoadingComponent,
        PanelComponent,
    ],
})

export class StagePanel {
    @Input() character!: Character;
    @Input() stage!: Stage;
    @Input() hub: Hub | null = null;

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

    get activity(): string {
        if (this.character?.combat?.inCombat) {
            return "In combat";
        }

        return this.character?.actions?.currentAction?.description ?? "Idle";
    }

    readonly span = TRAIL_SPAN;

    at(fraction: number): number {
        return TRAIL_START + fraction * TRAIL_SPAN;
    }

    objectiveLabel(objective: CharacterStageObjective): string {
        return OBJECTIVE_LABELS[objective.type] ?? objective.type;
    }

    onNextStage() {
        this.websocketService.send({
            type: 'CHARACTER_STAGE_NEXT',
            payload: {},
        });
    }
}
