# upstox_client::model::CasEligibleStatusData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**status** | `getStatus()` | utility::string_t | The CAS (Collateral Auction Session / Closing Auction Session) status of the segment. (one of: NORMAL_OPEN, NORMAL_CLOSE, PRE_OPEN_START, PRE_OPEN_END, CLOSING_START, CLOSING_END, CTS_CLOSE, CAS_LM_START, CAS_M_STOP, CAS_STOP)
**last_updated** | `getLastUpdated()` | int64_t | The timestamp (in milliseconds) when the CAS status was last updated.

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
