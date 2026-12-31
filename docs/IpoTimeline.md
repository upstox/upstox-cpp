# upstox_client::model::IpoTimeline

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**pre_apply_start_date** | `getPreApplyStartDate()` | utility::string_t | Date pre-apply opens, in yyyy-MM-dd
**application_start_date** | `getApplicationStartDate()` | utility::string_t | Date the issue opens for applications, in yyyy-MM-dd
**application_end_date** | `getApplicationEndDate()` | utility::string_t | Date the issue closes for applications, in yyyy-MM-dd
**allotment_start_date** | `getAllotmentStartDate()` | utility::string_t | Date allotment processing starts, in yyyy-MM-dd
**allotment_date** | `getAllotmentDate()` | utility::string_t | Date allotment is finalised, in yyyy-MM-dd
**refund_initiation_date** | `getRefundInitiationDate()` | utility::string_t | Date refunds are initiated for unallotted applications, in yyyy-MM-dd
**listing_date** | `getListingDate()` | utility::string_t | Date the share lists on the exchange, in yyyy-MM-dd
**mandate_end_date** | `getMandateEndDate()` | utility::string_t | Last date the UPI mandate can be approved, in yyyy-MM-dd

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
