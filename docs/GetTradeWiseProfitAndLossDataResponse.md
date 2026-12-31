# upstox_client::model::GetTradeWiseProfitAndLossDataResponse

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**status** | `getStatus()` | utility::string_t | One of: success, error, partial_success
**data** | `getData()` | std::vector&lt;std::shared_ptr&lt;[TradeWiseProfitAndLossData](TradeWiseProfitAndLossData.md)&gt;&gt; | Response data for trade wise data details
**metadata** | `getMetadata()` | std::shared_ptr&lt;[ProfitAndLossMetaDataWrapper](ProfitAndLossMetaDataWrapper.md)&gt; | 

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
