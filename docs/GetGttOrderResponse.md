# upstox_client::model::GetGttOrderResponse

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**status** | `getStatus()` | utility::string_t | One of: success, error, partial_success
**data** | `getData()` | std::vector&lt;std::shared_ptr&lt;[GttOrderDetails](GttOrderDetails.md)&gt;&gt; | Response data for order details
**metadata** | `getMetadata()` | std::shared_ptr&lt;[OrderMetadata](OrderMetadata.md)&gt; | 

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
