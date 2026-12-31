# upstox_client::model::MarginData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**margins** | `getMargins()` | std::vector&lt;std::shared_ptr&lt;[Margin](Margin.md)&gt;&gt; | Response data for instrument margin details
**required_margin** | `getRequiredMargin()` | double | Total margin required to execute the orders
**final_margin** | `getFinalMargin()` | double | Total margin after margin benefit

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
