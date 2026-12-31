# upstox_client::model::GetMutualFundOrdersResponse

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**status** | `getStatus()` | utility::string_t | One of: success, error, partial_success
**data** | `getData()` | std::vector&lt;std::shared_ptr&lt;[MutualFundOrderData](MutualFundOrderData.md)&gt;&gt; | Mutual fund orders in the requested window.
**meta_data** | `getMetaData()` | std::shared_ptr&lt;[MutualFundMetaData](MutualFundMetaData.md)&gt; | Meta data for mutual fund orders

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
