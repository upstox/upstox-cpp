# upstox_client::model::UsPlaceOrderRequest

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**quantity** | `getQuantity()` | double | Shares, up to 9 decimals; fractions only on fractionable stocks
**amount** | `getAmount()` | double | USD to invest, up to 2 decimals
**price** | `getPrice()` | double | Limit price in USD; not allowed for a market order
**validity** | `getValidity()` | utility::string_t | One of: DAY
**tag** | `getTag()` | utility::string_t | Free-form order tag, up to 40 characters
**instrument_key** | `getInstrumentKey()` | utility::string_t | US instrument key
**transaction_type** | `getTransactionType()` | utility::string_t | One of: BUY, SELL
**order_type** | `getOrderType()` | utility::string_t | One of: MARKET, LIMIT

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
