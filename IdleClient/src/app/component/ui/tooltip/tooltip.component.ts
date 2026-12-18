import { Component, ElementRef, OnDestroy, ViewChild } from "@angular/core";
import { CommonModule } from "@angular/common";

const VIEWPORT_MARGIN = 8;

/**
 * Balão que aparece ao passar o mouse sobre `[tooltip-target]`, com o conteúdo de `[tooltip-content]`.
 * O balão é um popover do navegador: vai para a camada superior, acima de qualquer `z-index` (a doca,
 * por exemplo) e fora do `overflow` dos painéis, e é posicionado a cada hover: abre abaixo do alvo ou,
 * se não couber, acima, sempre dentro da janela. Sem suporte a popover, cai num `fixed` comum.
 */
@Component({
    selector: "app-tooltip",
    templateUrl: "./tooltip.component.html",
    styleUrls: ["./tooltip.component.scss"],
    imports: [
        CommonModule
    ],
})

export class TooltipComponent implements OnDestroy {
    @ViewChild("container", { static: true }) private container!: ElementRef<HTMLElement>;
    @ViewChild("balloon", { static: true }) private balloon!: ElementRef<HTMLElement>;

    show(): void {
        const balloon = this.balloon.nativeElement;

        if (typeof balloon.showPopover === "function") {
            balloon.showPopover();

        } else {
            balloon.classList.add("shown");
        }

        this.place();
    }

    hide(): void {
        const balloon = this.balloon.nativeElement;

        if (typeof balloon.hidePopover === "function") {
            if (balloon.matches(":popover-open")) {
                balloon.hidePopover();
            }

        } else {
            balloon.classList.remove("shown");
        }
    }

    ngOnDestroy(): void {
        this.hide();
    }

    private place(): void {
        const target = this.container.nativeElement.getBoundingClientRect();
        const balloon = this.balloon.nativeElement;
        const { width, height } = balloon.getBoundingClientRect();

        const centered = target.left + target.width / 2 - width / 2;
        const left = Math.min(Math.max(centered, VIEWPORT_MARGIN), window.innerWidth - width - VIEWPORT_MARGIN);

        const fitsBelow = target.bottom + height + VIEWPORT_MARGIN <= window.innerHeight;
        const top = fitsBelow ? target.bottom : Math.max(VIEWPORT_MARGIN, target.top - height);

        balloon.style.left = `${left}px`;
        balloon.style.top = `${top}px`;
    }
}
