# upstox_client::model::UsOrderBookData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**name** | `getName()` | utility::string_t | 
**exchange** | `getExchange()` | utility::string_t | 
**validity** | `getValidity()` | utility::string_t | 
**price** | `getPrice()` | double | Limit price in USD
**quantity** | `getQuantity()` | double | Ordered shares
**amount** | `getAmount()` | double | USD amount for an amount order
**status** | `getStatus()` | utility::string_t | Order status, normalised from the US order book; an open order is scheduled while the market is closed (one of: complete, open, queued, cancelled, cancelled_partially, failed, failed_partially, expired, partially_complete, scheduled)
**variety** | `getVariety()` | utility::string_t | 
**tag** | `getTag()` | utility::string_t | 
**order_id** | `getOrderId()` | utility::string_t | Order id
**instrument_key** | `getInstrumentKey()` | utility::string_t | US instrument key
**trading_symbol** | `getTradingSymbol()` | utility::string_t | 
**order_type** | `getOrderType()` | utility::string_t | One of: MARKET, LIMIT
**transaction_type** | `getTransactionType()` | utility::string_t | 
**average_price** | `getAveragePrice()` | double | Average traded price in USD
**filled_quantity** | `getFilledQuantity()` | double | Traded shares
**pending_quantity** | `getPendingQuantity()` | double | Shares still to be traded
**status_message** | `getStatusMessage()` | utility::string_t | 
**status_message_raw** | `getStatusMessageRaw()` | utility::string_t | 
**order_timestamp** | `getOrderTimestamp()` | utility::string_t | When the order was placed, IST, yyyy-MM-dd HH:mm:ss
**exchange_timestamp** | `getExchangeTimestamp()` | utility::string_t | When the order was last updated, IST, yyyy-MM-dd HH:mm:ss

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
