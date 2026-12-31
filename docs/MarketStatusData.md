# upstox_client::model::MarketStatusData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**exchange** | `getExchange()` | utility::string_t | 
**status** | `getStatus()` | utility::string_t | 
**last_updated** | `getLastUpdated()` | int64_t | 
**cas_eligible_status** | `getCasEligibleStatus()` | std::shared_ptr&lt;[CasEligibleStatusData](CasEligibleStatusData.md)&gt; | CAS (Closing Auction Session) status of the segment. Present only for segments where CAS exists (e.g. NSE_EQ); absent otherwise.

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
