# upstox_client::model::UserIpResponseData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**primary_ip** | `getPrimaryIp()` | utility::string_t | Primary static IP; may be partially masked
**secondary_ip** | `getSecondaryIp()` | utility::string_t | Secondary static IP; may be partially masked
**primary_ip_updated_at** | `getPrimaryIpUpdatedAt()` | utility::string_t | ISO-8601 timestamp when primary IP was last changed.
**secondary_ip_updated_at** | `getSecondaryIpUpdatedAt()` | utility::string_t | ISO-8601 timestamp when secondary IP was last changed.
**primary_ip_family_members** | `getPrimaryIpFamilyMembers()` | std::vector&lt;std::shared_ptr&lt;[FamilyMemberData](FamilyMemberData.md)&gt;&gt; | 
**secondary_ip_family_members** | `getSecondaryIpFamilyMembers()` | std::vector&lt;std::shared_ptr&lt;[FamilyMemberData](FamilyMemberData.md)&gt;&gt; | 

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
