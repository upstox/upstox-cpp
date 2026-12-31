# upstox_client::model::IpoListingData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**id** | `getId()` | utility::string_t | IPO id (slug). Pass this as the id to the IPO details and apply APIs
**symbol** | `getSymbol()` | utility::string_t | Trading symbol of the issuer
**name** | `getName()` | utility::string_t | Name of the issuer
**status** | `getStatus()` | utility::string_t | Current stage of the IPO (one of: open, closed, listed, upcoming)
**isin** | `getIsin()` | utility::string_t | ISIN of the issue
**issue_type** | `getIssueType()` | utility::string_t | Issue type of the IPO. `regular` is a mainboard issue (one of: regular, sme)
**issue_size** | `getIssueSize()` | double | Total issue size in crores
**industry** | `getIndustry()` | utility::string_t | Industry the issuer operates in
**minimum_price** | `getMinimumPrice()` | double | Lower end of the price band, per share
**maximum_price** | `getMaximumPrice()` | double | Upper end of the price band, per share
**bidding_start_date** | `getBiddingStartDate()` | utility::string_t | Date bidding opens, in yyyy-MM-dd
**bidding_end_date** | `getBiddingEndDate()` | utility::string_t | Date bidding closes, in yyyy-MM-dd
**total_subscription** | `getTotalSubscription()` | utility::string_t | Overall subscription so far; null until the issue opens
**investors** | `getInvestors()` | std::vector&lt;std::shared_ptr&lt;[IpoInvestorType](IpoInvestorType.md)&gt;&gt; | Investor categories the issue accepts. Empty when the listing data carries none — the IPO details API is the authoritative source

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
