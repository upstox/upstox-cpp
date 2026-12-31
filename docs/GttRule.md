# upstox_client::model::GttRule

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**strategy** | `getStrategy()` | utility::string_t | Defines the strategy for the GTT order leg: ENTRY - First leg order STOPLOSS - Stop-loss order TARGET - Target order (one of: ENTRY, STOPLOSS, TARGET)
**trigger_type** | `getTriggerType()` | utility::string_t | Trigger type for each leg of the order (one of: ABOVE, BELOW, IMMEDIATE)
**trigger_price** | `getTriggerPrice()` | double | Trigger price for the GTT order leg
**trailing_gap** | `getTrailingGap()` | double | Optional parameter defining the trailing gap for the GTT order
**market_protection** | `getMarketProtection()` | double | Optional parameter defining the market protection percentage for the GTT order

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
