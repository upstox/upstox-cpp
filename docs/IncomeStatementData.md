# upstox_client::model::IncomeStatementData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**type** | `getType()` | utility::string_t | Report type: consolidated or standalone
**time_period** | `getTimePeriod()` | utility::string_t | Time period: yearly or quarterly
**units_in** | `getUnitsIn()` | utility::string_t | Unit of monetary values
**income_statement** | `getIncomeStatement()` | std::vector&lt;std::shared_ptr&lt;[IncomeStatementEntry](IncomeStatementEntry.md)&gt;&gt; | Income statement entries grouped by type (Revenue, Operating profit, Net profit)
**full_statement** | `getFullStatement()` | std::vector&lt;std::shared_ptr&lt;[FinancialStatementEntry](FinancialStatementEntry.md)&gt;&gt; | List of financial statement income statement items with historical values

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
