# upstox_client::model::GttModifyOrderRequest

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**type** | `getType()` | utility::string_t | Type of GTT order. It can be one of the following: SINGLE refers to a single-leg GTT order MULTIPLE refers to a multi-leg GTT order (one of: SINGLE, MULTIPLE)
**quantity** | `getQuantity()` | int32_t | Quantity with which the order is to be placed
**rules** | `getRules()` | std::vector&lt;std::shared_ptr&lt;[GttRule](GttRule.md)&gt;&gt; | List of rules defining the conditions for each leg in the GTT order
**gtt_order_id** | `getGttOrderId()` | utility::string_t | Unique identifier of the GTT order to be modified

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
