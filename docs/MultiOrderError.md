# upstox_client::model::MultiOrderError

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**message** | `getMessage()` | utility::string_t | Verbose message for the error state
**error_code** | `getErrorCode()` | utility::string_t | 
**property_path** | `getPropertyPath()` | utility::string_t | 
**InvalidValue** | `getInvalidValue()` | std::shared_ptr&lt;AnyType&gt; | 
**correlation_id** | `getCorrelationId()` | utility::string_t | A unique identifier for tracking individual orders within the batch

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
