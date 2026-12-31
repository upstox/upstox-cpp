# upstox_client::model::TradeData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**exchange** | `getExchange()` | utility::string_t | Exchange to which the order is associated (one of: NSE, NFO, CDS, BSE, BFO, BCD, MCX, NSCOM, NSE_EG)
**product** | `getProduct()` | utility::string_t | Shows if the order was either Intraday, Delivery, CO or OCO (one of: I, D, CO, OCO, MTF)
**trading_symbol** | `getTradingsymbol()` | utility::string_t | Shows the trading symbol which could be a combination of symbol name, instrument, expiry date etc
**trading_symbol** | `getTradingSymbol()` | utility::string_t | Shows the trading symbol which could be a combination of symbol name, instrument, expiry date etc
**instrument_token** | `getInstrumentToken()` | utility::string_t | Identifier issued by Upstox used for subscribing to live market quotes
**order_type** | `getOrderType()` | utility::string_t | Type of order. It can be one of the following MARKET refers to market order<br>LIMIT refers to Limit Order<br>SL refers to Stop Loss Limit<br>SL-M refers to Stop loss market (one of: MARKET, LIMIT, SL, SL-M)
**transaction_type** | `getTransactionType()` | utility::string_t | Indicates whether the order was a buy or sell order (one of: BUY, SELL)
**quantity** | `getQuantity()` | int32_t | The total quantity traded from this particular order
**exchange_order_id** | `getExchangeOrderId()` | utility::string_t | Unique order ID assigned by the exchange for the order placed
**order_id** | `getOrderId()` | utility::string_t | Unique order ID assigned internally for the order placed
**exchange_timestamp** | `getExchangeTimestamp()` | utility::string_t | User readable time at when the trade occurred
**average_price** | `getAveragePrice()` | double | Price at which the traded quantity is traded
**trade_id** | `getTradeId()` | utility::string_t | Trade ID generated from exchange towards traded transaction
**order_ref_id** | `getOrderRefId()` | utility::string_t | The order reference ID for which the order must be modified
**order_timestamp** | `getOrderTimestamp()` | utility::string_t | User readable timestamp at which the order was placed

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
