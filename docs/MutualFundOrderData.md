# upstox_client::model::MutualFundOrderData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**status** | `getStatus()` | utility::string_t | Current status of the order.
**folio** | `getFolio()` | utility::string_t | Folio number, when allotted.
**fund** | `getFund()` | utility::string_t | Display name of the fund.
**amount** | `getAmount()` | double | Order amount.
**variety** | `getVariety()` | utility::string_t | Order variety or channel-specific classification, if available.
**quantity** | `getQuantity()` | double | Units allotted or sold.
**price** | `getPrice()` | double | Price or NAV used for the transaction, when available.
**order_id** | `getOrderId()` | utility::string_t | Unique order identifier.
**exchange_order_id** | `getExchangeOrderId()` | utility::string_t | Exchange-generated order id, if available.
**instrument_key** | `getInstrumentKey()` | utility::string_t | ISIN of the fund, when available.
**status_message** | `getStatusMessage()` | utility::string_t | Human-readable status or rejection reason.
**order_timestamp** | `getOrderTimestamp()` | utility::string_t | Timestamp when the order was registered.
**exchange_timestamp** | `getExchangeTimestamp()` | utility::string_t | Exchange date for the order, if available.
**settlement_id** | `getSettlementId()` | utility::string_t | Exchange settlement id, if available.
**transaction_type** | `getTransactionType()` | utility::string_t | BUY or SELL.
**purchase_type** | `getPurchaseType()` | utility::string_t | FRESH or ADDITIONAL for buys, when available.
**last_price** | `getLastPrice()` | double | Last known NAV.
**average_price** | `getAveragePrice()` | double | Allotted or sold NAV.
**last_price_date** | `getLastPriceDate()` | utility::string_t | Date for which last NAV is available.

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
