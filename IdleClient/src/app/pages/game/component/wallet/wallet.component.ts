import { Component, Input, inject } from "@angular/core";

import { ImageComponent } from "../../../../component/ui";

import { CharacterWallet } from "../../../../model";

import { CurrencyService } from "../../../../service";

@Component({
    selector: "app-wallet",
    templateUrl: "./wallet.component.html",
    styleUrls: ["./wallet.component.scss"],
    imports: [
        ImageComponent,
    ],
})

export class WalletComponent {
    @Input() wallet: CharacterWallet | null = null;

    readonly currencyService = inject(CurrencyService);

    constructor() {
        this.currencyService.load();
    }
}
