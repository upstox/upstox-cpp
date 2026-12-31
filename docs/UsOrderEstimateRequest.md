# upstox_client::model::UsOrderEstimateRequest

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**quantity** | `getQuantity()` | double | Shares, up to 9 decimals; fractions only on fractionable stocks
**price** | `getPrice()` | double | Limit price in USD; required for a limit order. Optional for a market order, which is estimated at the last traded price and falls back to this price
**instrument_key** | `getInstrumentKey()` | utility::string_t | US instrument key
**transaction_type** | `getTransactionType()` | utility::string_t | One of: BUY, SELL
**order_type** | `getOrderType()` | utility::string_t | One of: MARKET, LIMIT

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
