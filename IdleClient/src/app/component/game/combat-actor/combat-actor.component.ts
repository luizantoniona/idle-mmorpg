import { Component, HostBinding, Input } from "@angular/core";

export type CombatFacing = "right" | "left";

/** Animates a fighter inside the battle SVG: a lunge when attacking, a shake and flash when hit, and a fall when dying. The content is projected and the pivot is the local origin, that is, the feet. */
@Component({
    selector: "g[app-combat-actor]",
    template: "<ng-content />",
    styleUrls: ["./combat-actor.component.scss"],
})

export class CombatActorComponent {
    /** Side the fighter attacks toward; sets the direction of the lunge and of the fall. */
    @Input() facing: CombatFacing = "right";
    /** Plays the lunge while true. */
    @Input() @HostBinding("class.attacking") attacking = false;
    /** Plays the shake and the flash while true. */
    @Input() @HostBinding("class.hurt") hurt = false;
    /** Keeps the fighter down while true. */
    @Input() @HostBinding("class.dead") dead = false;

    @HostBinding("style.--direction")
    get direction(): number {
        return this.facing === "right" ? 1 : -1;
    }
}
