# upstox_client::model::CashFlowData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**type** | `getType()` | utility::string_t | Report type: consolidated or standalone
**time_period** | `getTimePeriod()` | utility::string_t | Time period: yearly or quarterly
**units_in** | `getUnitsIn()` | utility::string_t | Unit of monetary values
**cash_flow** | `getCashFlow()` | std::vector&lt;std::shared_ptr&lt;[CashFlowEntry](CashFlowEntry.md)&gt;&gt; | Cash flow entries grouped by type (Operating, Investing, Financing)
**full_statement** | `getFullStatement()` | std::vector&lt;std::shared_ptr&lt;[FinancialStatementEntry](FinancialStatementEntry.md)&gt;&gt; | List of financial statement cash flow items with historical values

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
