# upstox_client::model::FinancialStatementEntry

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**particular** | `getParticular()` | utility::string_t | Type of financial statement line item
**history** | `getHistory()` | std::vector&lt;std::shared_ptr&lt;[HistoryItem](HistoryItem.md)&gt;&gt; | Historical values for this statement line item

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
