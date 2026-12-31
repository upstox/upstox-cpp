# upstox_client::model::MultiOrderResponse

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**status** | `getStatus()` | utility::string_t | One of: success, error, partial_success
**data** | `getData()` | std::vector&lt;std::shared_ptr&lt;[MultiOrderData](MultiOrderData.md)&gt;&gt; | Response data for multi order request
**errors** | `getErrors()` | std::vector&lt;std::shared_ptr&lt;[MultiOrderError](MultiOrderError.md)&gt;&gt; | Error details for multi order request
**summary** | `getSummary()` | std::shared_ptr&lt;[MultiOrderSummary](MultiOrderSummary.md)&gt; | Execution summary for multi order request

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
