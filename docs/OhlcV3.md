# upstox_client::model::OhlcV3

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**open** | `getOpen()` | double | The open price of the trading session
**high** | `getHigh()` | double | The high price of the trading session
**low** | `getLow()` | double | The low price of the trading session
**close** | `getClose()` | double | The close price of the symbol from the previous session of trading
**volume** | `getVolume()` | int64_t | The volume of the symbol traded in the session
**ts** | `getTs()` | int64_t | Starting timestamp of candle

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
