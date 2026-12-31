# upstox_client::model::MutualFundHoldingData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**folio** | `getFolio()` | utility::string_t | Folio number when available.
**fund** | `getFund()` | utility::string_t | Fund display name when available.
**pnl** | `getPnl()` | double | Unrealized P/L.
**quantity** | `getQuantity()` | double | Units held.
**instrument_key** | `getInstrumentKey()` | utility::string_t | ISIN of the fund, when available.
**average_price** | `getAveragePrice()` | double | Average cost per unit.
**last_price** | `getLastPrice()` | double | Last available NAV.
**last_price_date** | `getLastPriceDate()` | utility::string_t | Date for which last NAV is available.
**pledged_quantity** | `getPledgedQuantity()` | double | Units pledged as collateral when applicable.

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
