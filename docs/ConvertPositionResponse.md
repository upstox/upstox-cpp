# upstox_client::model::ConvertPositionResponse

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**status** | `getStatus()` | utility::string_t | One of: success, error, partial_success
**data** | `getData()` | std::shared_ptr&lt;[ConvertPositionData](ConvertPositionData.md)&gt; | Response data for convert position request
**errors** | `getErrors()` | std::vector&lt;std::shared_ptr&lt;[Problem](Problem.md)&gt;&gt; | Error details for convert position request

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
