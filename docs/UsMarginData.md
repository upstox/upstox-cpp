# upstox_client::model::UsMarginData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**margins** | `getMargins()` | std::vector&lt;std::shared_ptr&lt;[UsOrderMargin](UsOrderMargin.md)&gt;&gt; | One entry per order, in request order
**shortfall** | `getShortfall()` | double | required_margin minus available_to_invest, never below 0
**required_margin** | `getRequiredMargin()` | double | Sum of required margin across the orders
**available_to_invest** | `getAvailableToInvest()` | double | Buying power in the US wallet

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
