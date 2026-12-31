# upstox_client::model::UsMarginResponse

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**status** | `getStatus()` | utility::string_t | One of: success, error, partial_success
**data** | `getData()` | std::shared_ptr&lt;[UsMarginData](UsMarginData.md)&gt; | Required margin for the orders and whether the wallet covers them

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
