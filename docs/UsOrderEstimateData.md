# upstox_client::model::UsOrderEstimateData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**brokerage** | `getBrokerage()` | double | Upstox brokerage
**gst** | `getGst()` | double | GST on brokerage
**trade_value** | `getTradeValue()` | double | quantity x limit price, or quantity x last traded price for a market order (the request price when there is no last traded price)
**regulatory_fee** | `getRegulatoryFee()` | double | Regulatory fee as charged by the order service
**taf_fee** | `getTafFee()` | double | FINRA trading activity fee
**cat_fee** | `getCatFee()` | double | Consolidated audit trail fee
**total_charges** | `getTotalCharges()` | double | Sum of the charges above
**estimated_total** | `getEstimatedTotal()` | double | Buy: trade value plus charges. Sell: trade value minus charges. Null when the estimate carries no charges

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
