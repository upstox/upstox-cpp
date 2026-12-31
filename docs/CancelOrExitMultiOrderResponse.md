# upstox_client::model::CancelOrExitMultiOrderResponse

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**status** | `getStatus()` | utility::string_t | One of: success, error, partial_success
**data** | `getData()` | std::shared_ptr&lt;[CancelOrExitMultiOrderData](CancelOrExitMultiOrderData.md)&gt; | Response data for cancel or exit order request
**errors** | `getErrors()` | std::vector&lt;std::shared_ptr&lt;[CancelOrExitOrderErrorData](CancelOrExitOrderErrorData.md)&gt;&gt; | Error data for cancel or exit order request
**summary** | `getSummary()` | std::shared_ptr&lt;[BatchExecutionSummary](BatchExecutionSummary.md)&gt; | Execution summary for cancel or exit order request

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
