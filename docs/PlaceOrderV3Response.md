# upstox_client::model::PlaceOrderV3Response

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**status** | `getStatus()` | utility::string_t | One of: success, error, partial_success
**data** | `getData()` | std::shared_ptr&lt;[MultiOrderV3Data](MultiOrderV3Data.md)&gt; | 
**metadata** | `getMetadata()` | std::shared_ptr&lt;[OrderMetadata](OrderMetadata.md)&gt; | 

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
