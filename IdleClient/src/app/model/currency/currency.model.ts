/** Mirrors the server's `Domain::CurrencyTypeEnum`. A currency is identified by its type (there is one per type): `BASE` is the currency of item prices and of the economy. */
export const CurrencyType = {
    BASE: "CURRENCY_BASE",
    PREMIUM: "CURRENCY_PREMIUM",
} as const;

export type CurrencyType = typeof CurrencyType[keyof typeof CurrencyType];

export type Currency = {
    type: CurrencyType;
    name: string;
    symbol: string;
    icon: string;
};
