# upstox_client::model::MutualFundSipData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**fund** | `getFund()` | utility::string_t | Display name of the fund.
**status** | `getStatus()` | utility::string_t | ACTIVE, PAUSED, or CANCELLED.
**created** | `getCreated()` | utility::string_t | Timestamp when the SIP was registered.
**frequency** | `getFrequency()` | utility::string_t | Frequency (e.g. monthly, weekly).
**instalments** | `getInstalments()` | int64_t | Total number of instalments when applicable; -1 if open-ended.
**sip_id** | `getSipId()` | utility::string_t | Unique SIP identifier.
**sip_reg_number** | `getSipRegNumber()` | utility::string_t | SIP registration number when available.
**instrument_key** | `getInstrumentKey()` | utility::string_t | ISIN of the fund, when available.
**dividend_type** | `getDividendType()` | utility::string_t | Dividend option when available (e.g. growth, idcw).
**transaction_type** | `getTransactionType()` | utility::string_t | BUY or SELL.
**next_instalment** | `getNextInstalment()` | utility::string_t | Next instalment date.
**instalment_amount** | `getInstalmentAmount()` | double | Amount per instalment.
**last_instalment** | `getLastInstalment()` | utility::string_t | Last triggered instalment timestamp.
**pending_instalments** | `getPendingInstalments()` | int64_t | Pending instalments when applicable.
**instalment_day** | `getInstalmentDay()` | int64_t | Day of month for monthly SIPs when applicable.
**completed_instalments** | `getCompletedInstalments()` | int64_t | Completed instalment count when available.
**trigger_price** | `getTriggerPrice()` | double | Trigger price when applicable.
**sip_type** | `getSipType()` | utility::string_t | SIP channel/type (e.g. sip, amc_sip).

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
