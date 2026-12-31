# upstox_client::model::HolidayData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**date** | `getDate()` | utility::string_t | 
**description** | `getDescription()` | utility::string_t | 
**holiday_type** | `getHolidayType()` | utility::string_t | One of: ALL, SETTLEMENT_HOLIDAY, TRADING_HOLIDAY, SPECIAL_TIMING
**closed_exchanges** | `getClosedExchanges()` | std::vector&lt;utility::string_t&gt; | 
**open_exchanges** | `getOpenExchanges()` | std::vector&lt;std::shared_ptr&lt;[ExchangeTimingData](ExchangeTimingData.md)&gt;&gt; | 

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
