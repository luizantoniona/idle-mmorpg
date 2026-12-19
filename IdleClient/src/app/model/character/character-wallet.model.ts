/** Balance per currency type (`BASE`, `PREMIUM`; `GET /currencies` lists the currencies); a missing type means zero. */
export type CharacterWallet = Partial<Record<string, number>>;
