# upstox_client::model::BrokerageData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**total** | `getTotal()` | double | Total charges for the order
**brokerage** | `getBrokerage()` | double | Brokerage charges for the order
**taxes** | `getTaxes()` | std::shared_ptr&lt;[BrokerageTaxes](BrokerageTaxes.md)&gt; | Taxes levied on order
**otherTaxes** | `getOtherTaxes()` | std::shared_ptr&lt;[OtherTaxes](OtherTaxes.md)&gt; | Other charges levied
**other_charges** | `getOtherCharges()` | std::shared_ptr&lt;[OtherTaxes](OtherTaxes.md)&gt; | 
**dp_plan** | `getDpPlan()` | std::shared_ptr&lt;[DpPlan](DpPlan.md)&gt; | 

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
