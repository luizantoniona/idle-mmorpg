import { Component, Input } from "@angular/core";

import { CharacterWallet } from "../../../../model/character/character-wallet.model";

@Component({
    selector: "app-wallet",
    templateUrl: "./wallet.component.html",
    styleUrls: ["./wallet.component.scss"],
})

export class WalletComponent {
    @Input() wallet: CharacterWallet | null = null;
}
