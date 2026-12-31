# upstox_client::model::ProfitAndLossChargesData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**total** | `getTotal()` | double | Total charges for the user
**brokerage** | `getBrokerage()` | double | Brokerage charges for the order
**taxes** | `getTaxes()` | std::shared_ptr&lt;[ProfitAndLossChargesTaxes](ProfitAndLossChargesTaxes.md)&gt; | Taxes levied on order
**charges** | `getCharges()` | std::shared_ptr&lt;[ProfitAndLossOtherChargesTaxes](ProfitAndLossOtherChargesTaxes.md)&gt; | Other charges levied

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
