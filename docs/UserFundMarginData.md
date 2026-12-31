# upstox_client::model::UserFundMarginData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**used_margin** | `getUsedMargin()` | double | Positive values denote the amount blocked into an Open order or position.  Negative value denotes the amount being released.
**payin_amount** | `getPayinAmount()` | double | Instant payin will reflect here
**span_margin** | `getSpanMargin()` | double | Amount blocked on futures and options towards SPAN
**adhoc_margin** | `getAdhocMargin()` | double | Payin amount credited through a manual process
**notional_cash** | `getNotionalCash()` | double | The amount maintained for withdrawal
**available_margin** | `getAvailableMargin()` | double | Total margin available for trading
**exposure_margin** | `getExposureMargin()` | double | Amount blocked on futures and options towards Exposure

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
