import { Component, HostBinding, Input } from "@angular/core";

export type CombatFacing = "right" | "left";

/** Anima um combatente dentro do SVG da batalha: avanço ao atacar, tremida e flash ao ser atingido e queda ao morrer. O conteúdo é projetado e o pivô é a origem local, ou seja, os pés. */
@Component({
    selector: "g[app-combat-actor]",
    template: "<ng-content />",
    styleUrls: ["./combat-actor.component.scss"],
})

export class CombatActorComponent {
    /** Lado para onde o combatente ataca; define o sentido do avanço e da queda. */
    @Input() facing: CombatFacing = "right";
    /** Dispara o avanço enquanto verdadeiro. */
    @Input() @HostBinding("class.attacking") attacking = false;
    /** Dispara a tremida e o flash enquanto verdadeiro. */
    @Input() @HostBinding("class.hurt") hurt = false;
    /** Mantém o combatente caído enquanto verdadeiro. */
    @Input() @HostBinding("class.dead") dead = false;

    @HostBinding("style.--direction")
    get direction(): number {
        return this.facing === "right" ? 1 : -1;
    }
}
