# upstox_client::model::MarketQuoteSymbolV3

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**ohlc** | `getOhlc()` | std::shared_ptr&lt;[OhlcV3](OhlcV3.md)&gt; | 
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
**oi_day_high** | `getOiDayHigh()` | double | The highest open interest recorded on symbol during the day
**oi_day_low** | `getOiDayLow()` | double | The lowest open interest recorded on symbol during the day
**prev_close_price** | `getPrevClosePrice()` | double | The close price of the symbol from the previous session of trading
**year_high** | `getYearHigh()` | double | The highest price of the symbol over the trailing year
**year_low** | `getYearLow()` | double | The lowest price of the symbol over the trailing year
**previous_oi** | `getPreviousOi()` | double | The open interest of the symbol from the previous session (only F&O)
**indicative_equilibrium_price** | `getIndicativeEquilibriumPrice()` | double | The indicative equilibrium price discovered during the call auction session
**reference_price** | `getReferencePrice()` | double | The reference price against which the call auction price band is applied
**indicative_equilibrium_quantity** | `getIndicativeEquilibriumQuantity()` | int64_t | The indicative equilibrium quantity matched at the indicative equilibrium price
**indicative_imbalance_quantity_total** | `getIndicativeImbalanceQuantityTotal()` | int64_t | The total indicative imbalance quantity in the call auction order book
**indicative_imbalance_quantity_market** | `getIndicativeImbalanceQuantityMarket()` | int64_t | The market-order component of the indicative imbalance quantity in the call auction order book

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
