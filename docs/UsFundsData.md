# upstox_client::model::UsFundsData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**cash** | `getCash()` | double | Cash in the wallet
**available_to_trade** | `getAvailableToTrade()` | double | Buying power; includes unsettled instant-funding credit
**available_to_withdraw** | `getAvailableToWithdraw()` | double | Settled cash that can be withdrawn
**unsettled_cash** | `getUnsettledCash()` | double | Cash not yet settled: cash minus available_to_withdraw
**exchange_rate** | `getExchangeRate()` | double | Indicative USD to INR rate, for display only
**available_to_trade_inr** | `getAvailableToTradeInr()` | double | available_to_trade x exchange_rate
**available_to_withdraw_inr** | `getAvailableToWithdrawInr()` | double | available_to_withdraw x exchange_rate
**cash_inr** | `getCashInr()` | double | cash x exchange_rate
**unsettled_cash_inr** | `getUnsettledCashInr()` | double | unsettled_cash x exchange_rate

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
