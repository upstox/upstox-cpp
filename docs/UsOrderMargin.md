# upstox_client::model::UsOrderMargin

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**brokerage** | `getBrokerage()` | double | Upstox brokerage
**gst** | `getGst()` | double | GST on brokerage
**instrument_key** | `getInstrumentKey()` | utility::string_t | 
**transaction_type** | `getTransactionType()` | utility::string_t | 
**trade_value** | `getTradeValue()` | double | quantity x limit price, or quantity x last traded price for a market order
**required_margin** | `getRequiredMargin()` | double | Buy: trade value + brokerage + GST. Sell: 0

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
