# upstox_client::model::IncomeStatementEntry

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**category** | `getCategory()` | utility::string_t | Type of income statement entry: Revenue, Operating profit, or Net profit
**history** | `getHistory()` | std::vector&lt;std::shared_ptr&lt;[HistoryItem](HistoryItem.md)&gt;&gt; | Historical values for this income statement type

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
