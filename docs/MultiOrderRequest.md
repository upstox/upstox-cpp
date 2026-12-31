# upstox_client::model::MultiOrderRequest

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**quantity** | `getQuantity()` | int32_t | Quantity with which the order is to be placed
**product** | `getProduct()` | utility::string_t | Signifies if the order was either Intraday, Delivery, CO or OCO (one of: I, D)
**validity** | `getValidity()` | utility::string_t | It can be one of the following - DAY(default), IOC (one of: DAY, IOC)
**price** | `getPrice()` | double | Price at which the order will be placed
**tag** | `getTag()` | utility::string_t | 
**instrument_token** | `getInstrumentToken()` | utility::string_t | Key of the instrument
**order_type** | `getOrderType()` | utility::string_t | Type of order. It can be one of the following MARKET refers to market order LIMIT refers to Limit Order SL refers to Stop Loss Limit SL-M refers to Stop Loss Market (one of: MARKET, LIMIT, SL, SL-M)
**transaction_type** | `getTransactionType()` | utility::string_t | Indicates whether its a buy or sell order (one of: BUY, SELL)
**disclosed_quantity** | `getDisclosedQuantity()` | int32_t | The quantity that should be disclosed in the market depth
**trigger_price** | `getTriggerPrice()` | double | If the order is a stop loss order then the trigger price to be set is mentioned here
**correlation_id** | `getCorrelationId()` | utility::string_t | A unique identifier for tracking individual orders within the batch
**market_protection** | `getMarketProtection()` | double | Optional parameter defining the market protection percentage for the multi order

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
