# upstox_client::model::Margin

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**span_margin** | `getSpanMargin()` | double | Upfront margin mandatory by exchange for derivatives trade applicable on only FNO trade
**exposure_margin** | `getExposureMargin()` | double | Based on ELM percentage values provided by exchange, applicable on only FNO trade
**equity_margin** | `getEquityMargin()` | double | Margin applicable for any equity trade
**net_buy_premium** | `getNetBuyPremium()` | double | Option premium required.
**additional_margin** | `getAdditionalMargin()` | double | Application margin applicable on MCX FNO trade for certain commodities
**total_margin** | `getTotalMargin()` | double | Total margin required for the basket
**tender_margin** | `getTenderMargin()` | double | Tender margin

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
