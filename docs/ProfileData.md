# upstox_client::model::ProfileData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**email** | `getEmail()` | utility::string_t | E-mail address of the user; may be partially masked
**exchanges** | `getExchanges()` | std::vector&lt;utility::string_t&gt; | Lists the exchanges to which the user has access (one of: NSE, NFO, CDS, BSE, BFO, BCD, MCX, NSCOM, NSE_EG)
**products** | `getProducts()` | std::vector&lt;utility::string_t&gt; | Lists the products types to which the user has access (one of: I, D, CO, OCO, MTF)
**broker** | `getBroker()` | utility::string_t | The broker ID
**user_id** | `getUserId()` | utility::string_t | Uniquely identifies the user
**user_name** | `getUserName()` | utility::string_t | Name of the user; may be partially masked
**order_types** | `getOrderTypes()` | std::vector&lt;utility::string_t&gt; | Order types enabled for the user (one of: MARKET, LIMIT, SL, SL-M)
**user_type** | `getUserType()` | utility::string_t | Identifies the user's registered role at the broker. This will be individual for all retail users

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
