# upstox_client::model::ExpiredFutureData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**name** | `getName()` | utility::string_t | Name of the instrument
**segment** | `getSegment()` | utility::string_t | Segment of the instrument
**exchange** | `getExchange()` | utility::string_t | Exchange of the instrument
**expiry** | `getExpiry()` | utility::string_t | Expiry date of the instrument
**instrument_key** | `getInstrumentKey()` | utility::string_t | Unique key identifying the instrument
**exchange_token** | `getExchangeToken()` | utility::string_t | Token assigned by the exchange
**trading_symbol** | `getTradingSymbol()` | utility::string_t | Symbol used for trading
**tick_size** | `getTickSize()` | double | Minimum price movement
**lot_size** | `getLotSize()` | int64_t | Number of units per lot
**instrument_type** | `getInstrumentType()` | utility::string_t | Type of the instrument
**freeze_quantity** | `getFreezeQuantity()` | double | Maximum allowed quantity
**underlying_key** | `getUnderlyingKey()` | utility::string_t | Key of the underlying asset
**underlying_type** | `getUnderlyingType()` | utility::string_t | Type of the underlying asset
**underlying_symbol** | `getUnderlyingSymbol()` | utility::string_t | Symbol of the underlying asset
**minimum_lot** | `getMinimumLot()` | int64_t | Minimum lot size

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
