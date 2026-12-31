# upstox_client::model::OrderData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**exchange** | `getExchange()` | utility::string_t | Exchange to which the order is associated (one of: NSE, NFO, CDS, BSE, BFO, BCD, MCX, NSCOM, NSE_EG)
**price** | `getPrice()` | double | Price at which the order was placed
**product** | `getProduct()` | utility::string_t | Shows if the order was either Intraday, Delivery, CoverOrder or OneCancelsOther (one of: I, D, CO, OCO, MTF)
**quantity** | `getQuantity()` | int32_t | Quantity with which the order was placed
**status** | `getStatus()` | utility::string_t | Indicates the current status of the order. Valid order status’ are outlined in the table below
**tag** | `getTag()` | utility::string_t | Tag to uniquely identify an order
**validity** | `getValidity()` | utility::string_t | Order validity (DAY- Day and IOC- Immediate or Cancel (IOC) order) (one of: DAY, IOC, EOS)
**average_price** | `getAveragePrice()` | double | Average price at which the qty got traded
**disclosed_quantity** | `getDisclosedQuantity()` | int32_t | The quantity that should be disclosed in the market depth
**exchange_order_id** | `getExchangeOrderId()` | utility::string_t | Unique order ID assigned by the exchange for the order placed
**exchange_timestamp** | `getExchangeTimestamp()` | utility::string_t | User readable time at which the order was placed or updated
**instrument_token** | `getInstrumentToken()` | utility::string_t | Identifier issued by Upstox used for subscribing to live market quotes
**status_message** | `getStatusMessage()` | utility::string_t | Indicates the reason when any order is rejected, not modified or cancelled
**order_id** | `getOrderId()` | utility::string_t | Unique order ID assigned internally for the order placed
**order_request_id** | `getOrderRequestId()` | utility::string_t | Apart from 1st order it shows the count of how many requests were sent
**order_type** | `getOrderType()` | utility::string_t | Type of order. It can be one of the following MARKET refers to market order<br>LIMIT refers to Limit Order<br>SL refers to Stop Loss Limit<br>SL-M refers to Stop loss market (one of: MARKET, LIMIT, SL, SL-M)
**parent_order_id** | `getParentOrderId()` | utility::string_t | In case the order is part of the second or third leg of a CO or OCO, the parent order ID is indicated here
**trading_symbol** | `getTradingsymbol()` | utility::string_t | Shows the trading symbol of the instrument
**trading_symbol** | `getTradingSymbol()` | utility::string_t | Shows the trading symbol of the instrument
**order_timestamp** | `getOrderTimestamp()` | utility::string_t | User readable timestamp at which the order was placed
**filled_quantity** | `getFilledQuantity()` | int32_t | The total quantity traded from this particular order
**transaction_type** | `getTransactionType()` | utility::string_t | Indicates whether the order was a buy or sell order (one of: BUY, SELL)
**trigger_price** | `getTriggerPrice()` | double | If the order was a stop loss order then the trigger price set is mentioned here
**placed_by** | `getPlacedBy()` | utility::string_t | Uniquely identifies the user
**variety** | `getVariety()` | utility::string_t | Order complexity

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
