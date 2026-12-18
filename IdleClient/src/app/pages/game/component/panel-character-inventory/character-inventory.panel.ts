import { Component, Input, OnChanges, inject } from "@angular/core";
import { CommonModule } from "@angular/common";

import { PanelComponent } from "../../../../component/ui";

import { ItemComponent } from "../../../../component/game";

import { Character } from "../../../../model";
import { Item } from "../../../../model";

import { WebsocketService } from "../../../../service";

/**
 * Mochila em dois painéis: o equipamento (itens cuja categoria algum slot aceita) e todo o resto
 * (consumíveis, minérios, materiais). As listas são calculadas quando o personagem muda, não em
 * getters, para não devolver um array novo a cada verificação de mudanças.
 */
@Component({
    selector: "app-character-inventory-panel",
    templateUrl: "./character-inventory.panel.html",
    styleUrls: ["./character-inventory.panel.scss"],
    imports: [
        CommonModule,
        PanelComponent,
        ItemComponent,
    ],
})

export class CharacterInventoryPanel implements OnChanges {
    @Input() character!: Character;

    gear: Item[] = [];
    supplies: Item[] = [];

    private websocketService = inject(WebsocketService);

    ngOnChanges(): void {
        const items = this.character?.inventory?.items ?? [];
        const gearCategories = new Set((this.character?.equipment?.slots ?? []).flatMap(slot => slot.categories));

        this.gear = items.filter(item => gearCategories.has(item.category));
        this.supplies = items.filter(item => !gearCategories.has(item.category));
    }

    sendMessage(data: any): void {
        this.websocketService.send(data);
    }

    useItem(item: Item | null) {
        this.sendMessage({
            type: "CHARACTER_ITEM_USE",
            payload: {
                item: item ? item.id : ""
            }
        });
    }
}
