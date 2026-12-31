# upstox_client::model::IpoDetailsData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**id** | `getId()` | utility::string_t | IPO id (slug). Pass this as the id to the apply API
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
**daily_start_time** | `getDailyStartTime()` | utility::string_t | Time bidding opens each day, in HH:mm IST
**daily_end_time** | `getDailyEndTime()` | utility::string_t | Time bidding closes each day, in HH:mm IST
**face_value** | `getFaceValue()` | double | Face value of one share
**tick_size** | `getTickSize()` | double | Minimum price increment for a bid
**lot_size** | `getLotSize()` | int32_t | Number of shares in one lot
**minimum_quantity** | `getMinimumQuantity()` | int32_t | Smallest quantity that can be bid for; bids must be in multiples of the lot size
**cut_off_price** | `getCutOffPrice()` | double | Cut-off price for retail applications
**listing_price** | `getListingPrice()` | double | Price the share listed at; null until listing
**listing_exchange** | `getListingExchange()` | utility::string_t | Exchange(s) the issue lists on. Comma-separated when the issue lists on more than one
**rhp_url** | `getRhpUrl()` | utility::string_t | Link to the Red Herring Prospectus
**drhp_url** | `getDrhpUrl()` | utility::string_t | Link to the Draft Red Herring Prospectus
**timeline** | `getTimeline()` | std::shared_ptr&lt;[IpoTimeline](IpoTimeline.md)&gt; | Key dates for the issue, from pre-apply through listing
**registrar_info** | `getRegistrarInfo()` | std::shared_ptr&lt;[IpoRegistrarInfo](IpoRegistrarInfo.md)&gt; | Registrar handling the issue
**total_subscription** | `getTotalSubscription()` | utility::string_t | Overall subscription so far; null until the issue opens
**investors** | `getInvestors()` | std::vector&lt;std::shared_ptr&lt;[IpoInvestorType](IpoInvestorType.md)&gt;&gt; | Investor categories the issue accepts

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
