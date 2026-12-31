# upstox_client::model::CompetitorData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**company_profile** | `getCompanyProfile()` | utility::string_t | Business description of the company
**sector** | `getSector()` | utility::string_t | Sector the company belongs to
**sector_market_cap_inr** | `getSectorMarketCapInr()` | std::shared_ptr&lt;[SectorMarketCapAmount](SectorMarketCapAmount.md)&gt; | Sector market capitalisation in INR
**sector_market_cap_usd** | `getSectorMarketCapUsd()` | std::shared_ptr&lt;[SectorMarketCapAmount](SectorMarketCapAmount.md)&gt; | Sector market capitalisation in USD
**instrument_key** | `getInstrumentKey()` | utility::string_t | Instrument key of the competitor company

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
