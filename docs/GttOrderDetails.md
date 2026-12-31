# upstox_client::model::GttOrderDetails

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**type** | `getType()` | utility::string_t | 
**exchange** | `getExchange()` | utility::string_t | 
**quantity** | `getQuantity()` | int32_t | 
**product** | `getProduct()` | utility::string_t | 
**rules** | `getRules()` | std::vector&lt;std::shared_ptr&lt;[Rule](Rule.md)&gt;&gt; | 
**trading_symbol** | `getTradingSymbol()` | utility::string_t | 
**instrument_token** | `getInstrumentToken()` | utility::string_t | 
**gtt_order_id** | `getGttOrderId()` | utility::string_t | 
**expires_at** | `getExpiresAt()` | int64_t | 
**created_at** | `getCreatedAt()` | int64_t | 

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
