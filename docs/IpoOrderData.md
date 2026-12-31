# upstox_client::model::IpoOrderData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**id** | `getId()` | utility::string_t | Reference id of the IPO the application was placed against
**symbol** | `getSymbol()` | utility::string_t | Trading symbol of the issuer
**exchange** | `getExchange()` | utility::string_t | Exchange the application was submitted to. Casing follows the exchange feed and may vary
**request_id** | `getRequestId()` | utility::string_t | Id of the request that created the application
**order_id** | `getOrderId()` | utility::string_t | Application id. Pass this as order_id to the get-order and cancel-order APIs
**status** | `getStatus()` | utility::string_t | Lifecycle stage of the application. Known values: awaiting_mandate, ipo_allotted, ipo_not_allotted, application_deleted
**order_status** | `getOrderStatus()` | utility::string_t | Outcome of the application. Known values: success, allotted, not_allotted
**payment_status** | `getPaymentStatus()` | utility::string_t | State of the UPI mandate backing the application. Known values: pending, mandate_accepted
**category** | `getCategory()` | utility::string_t | Investor category the application was placed under. IND (individual) and HNI can be applied for; EMP appears on employee-quota applications
**issue_type** | `getIssueType()` | utility::string_t | Issue type of the IPO. `regular` is a mainboard issue (one of: regular, sme)
**reason** | `getReason()` | utility::string_t | Free-text reason from the exchange or registrar explaining the current status
**upi** | `getUpi()` | utility::string_t | UPI id the mandate was raised against; may be partially masked
**upi_amount_blocked** | `getUpiAmountBlocked()` | utility::string_t | Amount blocked in the applicant's bank account for this application, as a decimal string. Absent until the mandate is accepted
**nse_submitted_date** | `getNseSubmittedDate()` | utility::string_t | When the application was submitted to NSE, in yyyy-MM-dd'T'HH:mm:ss; null if not submitted there
**bse_submitted_date** | `getBseSubmittedDate()` | utility::string_t | When the application was submitted to BSE, in yyyy-MM-dd'T'HH:mm:ss; null if not submitted there
**mandate_approved_date** | `getMandateApprovedDate()` | utility::string_t | When the UPI mandate was approved; null until approved
**rejection_date** | `getRejectionDate()` | utility::string_t | When the application was rejected; null unless rejected
**mandate_rejection_date** | `getMandateRejectionDate()` | utility::string_t | When the UPI mandate was rejected; null unless rejected
**cancel_requested_date** | `getCancelRequestedDate()` | utility::string_t | When cancellation was requested; null unless a cancellation was raised
**cancel_accepted_date** | `getCancelAcceptedDate()` | utility::string_t | When cancellation was accepted; null unless the cancellation completed
**units_allotted** | `getUnitsAllotted()` | int32_t | Shares allotted. 0 until allotment completes, and on applications that were not allotted
**bids** | `getBids()` | std::vector&lt;std::shared_ptr&lt;[IpoOrderBid](IpoOrderBid.md)&gt;&gt; | Bids placed in this application
**created_at** | `getCreatedAt()` | utility::string_t | When the application was created, in yyyy-MM-dd'T'HH:mm:ss
**last_updated_at** | `getLastUpdatedAt()` | utility::string_t | When the application was last updated, in yyyy-MM-dd'T'HH:mm:ss

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
