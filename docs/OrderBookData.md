# upstox_client::model::OrderBookData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**exchange** | `getExchange()` | utility::string_t | Exchange to which the order is associated (one of: NSE, NFO, CDS, BSE, BFO, BCD, MCX, NSCOM, NSE_EG)
**product** | `getProduct()` | utility::string_t | Shows if the order was either Intraday, Delivery, CoverOrder or OneCancelsOther (one of: I, D, CO, OCO, MTF)
**price** | `getPrice()` | double | Price at which the order was placed
**quantity** | `getQuantity()` | int32_t | Quantity with which the order was placed
**status** | `getStatus()` | utility::string_t | Indicates the current status of the order. Valid order status’ are outlined in the table below
**guid** | `getGuid()` | utility::string_t | 
**tag** | `getTag()` | utility::string_t | Tag to uniquely identify an order
**instrument_token** | `getInstrumentToken()` | utility::string_t | Identifier issued by Upstox used for subscribing to live market quotes
**placed_by** | `getPlacedBy()` | utility::string_t | Uniquely identifies the user
**trading_symbol** | `getTradingsymbol()` | utility::string_t | Shows the trading symbol of the instrument
**trading_symbol** | `getTradingSymbol()` | utility::string_t | Shows the trading symbol of the instrument
**order_type** | `getOrderType()` | utility::string_t | Type of order. It can be one of the following MARKET refers to market order<br>LIMIT refers to Limit Order<br>SL refers to Stop Loss Limit<br>SL-M refers to Stop loss market (one of: MARKET, LIMIT, SL, SL-M)
**validity** | `getValidity()` | utility::string_t | Order validity (DAY- Day and IOC- Immediate or Cancel (IOC) order) (one of: DAY, IOC, EOS)
**trigger_price** | `getTriggerPrice()` | double | If the order was a stop loss order then the trigger price set is mentioned here
**disclosed_quantity** | `getDisclosedQuantity()` | int32_t | The quantity that should be disclosed in the market depth
**transaction_type** | `getTransactionType()` | utility::string_t | Indicates whether the order was a buy or sell order (one of: BUY, SELL)
**average_price** | `getAveragePrice()` | double | Average price at which the qty got traded
**filled_quantity** | `getFilledQuantity()` | int32_t | The total quantity traded from this particular order
**pending_quantity** | `getPendingQuantity()` | int32_t | Pending quantity to be filled
**status_message** | `getStatusMessage()` | utility::string_t | Indicates the reason when any order is rejected, not modified or cancelled
**status_message_raw** | `getStatusMessageRaw()` | utility::string_t | Description of the order's status as received from RMS
**exchange_order_id** | `getExchangeOrderId()` | utility::string_t | Unique order ID assigned by the exchange for the order placed
**parent_order_id** | `getParentOrderId()` | utility::string_t | In case the order is part of the second or third leg of a CO or OCO, the parent order ID is indicated here
**order_id** | `getOrderId()` | utility::string_t | Unique order ID assigned internally for the order placed
**variety** | `getVariety()` | utility::string_t | Order complexity
**order_timestamp** | `getOrderTimestamp()` | utility::string_t | User readable timestamp at which the order was placed
**exchange_timestamp** | `getExchangeTimestamp()` | utility::string_t | User readable time at which the order was placed or updated
**order_request_id** | `getOrderRequestId()` | utility::string_t | Apart from 1st order it shows the count of how many requests were sent
**order_ref_id** | `getOrderRefId()` | utility::string_t | The order reference ID for which the order must be modified

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
