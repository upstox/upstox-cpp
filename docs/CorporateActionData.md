# upstox_client::model::CorporateActionData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**name** | `getName()` | utility::string_t | Type of corporate action
**expiry_date** | `getExpiryDate()` | utility::string_t | Ex-date or expiry date of the action
**amount** | `getAmount()` | double | Amount associated with the action
**ratio** | `getRatio()` | utility::string_t | Ratio for bonus or split actions
**event_details** | `getEventDetails()` | std::vector&lt;std::shared_ptr&lt;[CorporateActionEventDetail](CorporateActionEventDetail.md)&gt;&gt; | Detailed event fields for the corporate action

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
