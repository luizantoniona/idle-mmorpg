import { Component, Input, OnChanges, OnDestroy } from "@angular/core";

import { CharacterEffect } from "../../../model";

const REFRESH_MS = 250;
const SECONDS_PER_MINUTE = 60;

/**
 * Active regeneration from consumables: one card per effect with what it restores each second, the time left
 * and a bar. The server only sends the effects when they start, stack or end, so the countdown runs here from
 * the `remaining` it received; each new message resets it.
 */
@Component({
    selector: "app-effects",
    templateUrl: "./effects.component.html",
    styleUrls: ["./effects.component.scss"],
})

export class EffectsComponent implements OnChanges, OnDestroy {
    @Input() effects: CharacterEffect[] = [];

    private receivedAt = Date.now();
    private timer?: ReturnType<typeof setInterval>;

    /** Does nothing on purpose: the timer only exists so change detection runs and the countdown redraws. */
    private readonly refreshView = (): void => undefined;

    ngOnChanges(): void {
        this.receivedAt = Date.now();

        if (this.effects?.length && !this.timer) {
            this.timer = setInterval(this.refreshView, REFRESH_MS);

        } else if (!this.effects?.length) {
            this.stopTimer();
        }
    }

    ngOnDestroy(): void {
        this.stopTimer();
    }

    remaining(effect: CharacterEffect): number {
        return Math.max(0, effect.remaining - (Date.now() - this.receivedAt) / 1000);
    }

    percent(effect: CharacterEffect): number {
        return effect.duration > 0 ? this.remaining(effect) / effect.duration * 100 : 0;
    }

    timeText(effect: CharacterEffect): string {
        const seconds = Math.ceil(this.remaining(effect));

        if (seconds < SECONDS_PER_MINUTE) {
            return `${seconds}s`;
        }

        const rest = seconds % SECONDS_PER_MINUTE;

        return `${Math.floor(seconds / SECONDS_PER_MINUTE)}:${rest < 10 ? "0" : ""}${rest}`;
    }

    restores(effect: CharacterEffect): string {
        return [
            effect.health > 0 ? `+${effect.health} health` : "",
            effect.mana > 0 ? `+${effect.mana} mana` : "",
            effect.stamina > 0 ? `+${effect.stamina} stamina` : "",
        ].filter(part => part).join(", ") + " /s";
    }

    private stopTimer(): void {
        clearInterval(this.timer);
        this.timer = undefined;
    }
}
