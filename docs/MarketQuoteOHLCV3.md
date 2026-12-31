# upstox_client::model::MarketQuoteOHLCV3

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**last_price** | `getLastPrice()` | double | The last traded price of symbol
**instrument_token** | `getInstrumentToken()` | utility::string_t | 
**prev_ohlc** | `getPrevOhlc()` | std::shared_ptr&lt;[OhlcV3](OhlcV3.md)&gt; | 
**live_ohlc** | `getLiveOhlc()` | std::shared_ptr&lt;[OhlcV3](OhlcV3.md)&gt; | 

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
