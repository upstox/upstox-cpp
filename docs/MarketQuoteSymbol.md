# upstox_client::model::MarketQuoteSymbol

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**ohlc** | `getOhlc()` | std::shared_ptr&lt;[Ohlc](Ohlc.md)&gt; | 
**depth** | `getDepth()` | std::shared_ptr&lt;[DepthMap](DepthMap.md)&gt; | 
**timestamp** | `getTimestamp()` | utility::string_t | Time in milliseconds at which the feeds was updated
**instrument_token** | `getInstrumentToken()` | utility::string_t | Key issued by Upstox for the instrument
**symbol** | `getSymbol()` | utility::string_t | Shows the trading symbol of the instrument
**last_price** | `getLastPrice()` | double | The last traded price of symbol
**volume** | `getVolume()` | int64_t | The volume traded today on symbol
**average_price** | `getAveragePrice()` | double | Average price
**oi** | `getOi()` | double | Total number of outstanding contracts held by market participants exchange-wide (only F&O)
**net_change** | `getNetChange()` | double | The absolute change from yesterday's close to last traded price
**total_buy_quantity** | `getTotalBuyQuantity()` | double | The total number of bid quantity available for trading
**total_sell_quantity** | `getTotalSellQuantity()` | double | The total number of ask quantity available for trading
**lower_circuit_limit** | `getLowerCircuitLimit()` | double | The lower circuit of symbol
**upper_circuit_limit** | `getUpperCircuitLimit()` | double | The upper circuit of symbol
**last_trade_time** | `getLastTradeTime()` | utility::string_t | Time in milliseconds at which last trade happened
**oi_day_high** | `getOiDayHigh()` | double | 
**oi_day_low** | `getOiDayLow()` | double | 

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
