# upstox_client::model::ModifyOrderRequest

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**quantity** | `getQuantity()` | int32_t | Quantity with which the order was placed
**validity** | `getValidity()` | utility::string_t | Order validity (DAY- Day and IOC- Immediate or Cancel (IOC) order) (one of: DAY, IOC)
**price** | `getPrice()` | double | Price at which the order was placed
**order_id** | `getOrderId()` | utility::string_t | The order ID for which the order must be modified
**order_type** | `getOrderType()` | utility::string_t | Type of order. It can be one of the following MARKET refers to market order LIMILT refers to Limit Order SL refers to Stop Loss Limit SL-M refers to Stop Loss Market (one of: MARKET, LIMIT, SL, SL-M)
**disclosed_quantity** | `getDisclosedQuantity()` | int32_t | The quantity that should be disclosed in the market depth
**trigger_price** | `getTriggerPrice()` | double | If the order is a stop loss order then the trigger price to be set is mentioned here
**market_protection** | `getMarketProtection()` | double | Optional market price protection percentage; -1 lets the exchange decide

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
