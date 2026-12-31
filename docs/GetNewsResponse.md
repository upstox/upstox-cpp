# upstox_client::model::GetNewsResponse

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**status** | `getStatus()` | utility::string_t | One of: success, error, partial_success
**data** | `getData()` | std::map&lt;utility::string_t, std::vector&lt;std::shared_ptr&lt;[NewsItemData](NewsItemData.md)&gt;&gt;&gt; | 
**metadata** | `getMetadata()` | std::shared_ptr&lt;[NewsResponseMetaData](NewsResponseMetaData.md)&gt; | 

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
