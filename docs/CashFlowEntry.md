# upstox_client::model::CashFlowEntry

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**category** | `getCategory()` | utility::string_t | Type of cash flow: Operating, Investing, or Financing
**history** | `getHistory()` | std::vector&lt;std::shared_ptr&lt;[HistoryItem](HistoryItem.md)&gt;&gt; | Historical cash flow values for this type

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
