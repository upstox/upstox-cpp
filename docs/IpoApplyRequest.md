# upstox_client::model::IpoApplyRequest

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**id** | `getId()` | utility::string_t | IPO id (slug) to apply for, as returned in `id` by the IPO listing and details APIs
**upi** | `getUpi()` | utility::string_t | UPI id used to block the application amount
**category** | `getCategory()` | utility::string_t | Investor category to apply under. Must be one the issue accepts — see `investors[].category` in the IPO details API (one of: IND, HNI)
**bids** | `getBids()` | std::vector&lt;std::shared_ptr&lt;[IpoBidRequest](IpoBidRequest.md)&gt;&gt; | List of bids for the application (1 to 3 bids)

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
