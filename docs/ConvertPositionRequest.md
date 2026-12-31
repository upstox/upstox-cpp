# upstox_client::model::ConvertPositionRequest

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**instrument_token** | `getInstrumentToken()` | utility::string_t | Key of the instrument
**new_product** | `getNewProduct()` | utility::string_t | Indicates the new product to use for the convert positions (one of: I, D, CO, OCO, MTF)
**old_product** | `getOldProduct()` | utility::string_t | Indicates the old product to use for the convert positions (one of: I, D, CO, OCO, MTF)
**transaction_type** | `getTransactionType()` | utility::string_t | Indicates whether its a buy(b) or sell(s) order (one of: BUY, SELL)
**quantity** | `getQuantity()` | int32_t | Quantity with which the position to convert

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
