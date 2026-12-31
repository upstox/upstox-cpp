# upstox_client::model::SearchInstrumentResponse

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**status** | `getStatus()` | utility::string_t | One of: success, error, partial_success
**data** | `getData()` | std::vector&lt;std::shared_ptr&lt;[InstrumentData](InstrumentData.md)&gt;&gt; | Response data for search instrument request
**meta_data** | `getMetaData()` | std::shared_ptr&lt;[SearchMetaData](SearchMetaData.md)&gt; | Meta data for search instrument response

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
