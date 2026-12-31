# upstox_client::model::HoldingsData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**isin** | `getIsin()` | utility::string_t | The standard ISIN representing stocks listed on multiple exchanges
**cnc_used_quantity** | `getCncUsedQuantity()` | int32_t | Quantity either blocked towards open or completed order
**collateral_type** | `getCollateralType()` | utility::string_t | Category of collateral assigned by RMS
**company_name** | `getCompanyName()` | utility::string_t | Name of the company
**haircut** | `getHaircut()` | double | This is the haircut percentage applied from RMS (applicable incase of collateral)
**product** | `getProduct()` | utility::string_t | Shows if the order was either Intraday, Delivery, CO or OCO
**quantity** | `getQuantity()` | int32_t | The total holding qty
**trading_symbol** | `getTradingsymbol()` | utility::string_t | Shows the trading symbol of the instrument
**last_price** | `getLastPrice()` | double | The last traded price of the instrument
**close_price** | `getClosePrice()` | double | Closing price of the instrument from the last trading day
**pnl** | `getPnl()` | double | Profit and Loss
**day_change** | `getDayChange()` | double | Day's change in absolute value for the stock
**day_change_percentage** | `getDayChangePercentage()` | double | Day's change in percentage for the stock
**instrument_token** | `getInstrumentToken()` | utility::string_t | Key issued by Upstox for the instrument
**average_price** | `getAveragePrice()` | double | Average price at which the net holding quantity was acquired
**collateral_quantity** | `getCollateralQuantity()` | int32_t | Quantity marked as collateral by RMS on users request
**collateral_update_quantity** | `getCollateralUpdateQuantity()` | int32_t | 
**trading_symbol** | `getTradingSymbol()` | utility::string_t | Shows the trading symbol of the instrument
**t1_quantity** | `getT1Quantity()` | int32_t | Quantity on T+1 day after order execution
**exchange** | `getExchange()` | utility::string_t | Exchange of the trading symbol (one of: NSE, NFO, CDS, BSE, BFO, BCD, MCX, NSCOM, NSE_EG)

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
