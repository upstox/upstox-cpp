# upstox_client::model::Instrument

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**instrument_key** | `getInstrumentKey()` | utility::string_t | Instrument Key of the Instrument
**quantity** | `getQuantity()` | int32_t | Quantity of the instrument to buy or sell for margin calculation
**product** | `getProduct()` | utility::string_t | Product with which the order is to be placed
**transaction_type** | `getTransactionType()` | utility::string_t | Indicates whether its a BUY or SELL order
**price** | `getPrice()` | double | price

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
