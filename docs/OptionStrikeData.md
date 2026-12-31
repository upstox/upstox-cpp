# upstox_client::model::OptionStrikeData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**expiry** | `getExpiry()` | utility::string_t | 
**pcr** | `getPcr()` | double | 
**strike_price** | `getStrikePrice()` | double | 
**underlying_key** | `getUnderlyingKey()` | utility::string_t | 
**underlying_spot_price** | `getUnderlyingSpotPrice()` | double | 
**call_options** | `getCallOptions()` | std::shared_ptr&lt;[PutCallOptionChainData](PutCallOptionChainData.md)&gt; | 
**put_options** | `getPutOptions()` | std::shared_ptr&lt;[PutCallOptionChainData](PutCallOptionChainData.md)&gt; | 

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
