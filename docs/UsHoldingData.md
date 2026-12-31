# upstox_client::model::UsHoldingData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**exchange** | `getExchange()` | utility::string_t | 
**quantity** | `getQuantity()` | double | Shares held
**pnl** | `getPnl()` | double | Unrealised P&L in USD: current_value minus invested_value, negated for a short
**instrument_key** | `getInstrumentKey()` | utility::string_t | US instrument key
**trading_symbol** | `getTradingSymbol()` | utility::string_t | 
**company_name** | `getCompanyName()` | utility::string_t | 
**average_price** | `getAveragePrice()` | double | Average buy price in USD
**available_quantity** | `getAvailableQuantity()` | double | Shares free to sell
**transaction_type** | `getTransactionType()` | utility::string_t | Position direction as sent by the holdings service: long or short
**invested_value** | `getInvestedValue()` | double | quantity x average_price, in USD
**last_price** | `getLastPrice()` | double | Last traded price in USD; null when market data is unavailable
**previous_close** | `getPreviousClose()` | double | Previous close in USD; null when market data is unavailable
**current_value** | `getCurrentValue()` | double | quantity x last_price, in USD
**day_pnl** | `getDayPnl()` | double | Today's P&L in USD: quantity x (last_price minus previous_close), negated for a short

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
