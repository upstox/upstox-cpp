# upstox_client::model::TradeWiseProfitAndLossData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**quantity** | `getQuantity()` | double | The quantity of stock traded
**isin** | `getIsin()` | utility::string_t | ISIN of the stock
**scrip_name** | `getScripName()` | utility::string_t | Name of the scrip traded
**trade_type** | `getTradeType()` | utility::string_t | FUT - Futures   OPT - Options    EQ - Equity
**buy_date** | `getBuyDate()` | utility::string_t | The date on which the stock was bought
**buy_average** | `getBuyAverage()` | double | The average rate at which each quantity of the stock was bought
**sell_date** | `getSellDate()` | utility::string_t | The date on which the stock was sold
**sell_average** | `getSellAverage()` | double | The average rate at which each quantity of the stock was sold
**buy_amount** | `getBuyAmount()` | double | Total buy amount
**sell_amount** | `getSellAmount()` | double | Total sell amount

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
