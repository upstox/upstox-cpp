# upstox_client::model::PositionData

## Properties

JSON field | Getter | Type | Description
------------ | ------------- | ------------- | -------------
**exchange** | `getExchange()` | utility::string_t | Exchange to which the order is associated (one of: NSE, NFO, CDS, BSE, BFO, BCD, MCX, NSCOM, NSE_EG)
**multiplier** | `getMultiplier()` | double | The quantity/lot size multiplier used for calculating P&Ls
**value** | `getValue()` | double | Net value of the position
**pnl** | `getPnl()` | double | Profit and loss - net returns on the position
**product** | `getProduct()` | utility::string_t | Shows if the order was either Intraday, Delivery, CO or OCO
**instrument_token** | `getInstrumentToken()` | utility::string_t | Key issued by Upstox for the instrument
**average_price** | `getAveragePrice()` | double | Average price at which the net position quantity was acquired
**buy_value** | `getBuyValue()` | double | Net value of the bought quantities
**overnight_quantity** | `getOvernightQuantity()` | int32_t | Quantity held previously and carried forward over night
**day_buy_value** | `getDayBuyValue()` | double | Amount at which the quantity is bought during the day
**day_buy_price** | `getDayBuyPrice()` | double | Average price at which the day qty was bought. Default is empty string
**overnight_buy_amount** | `getOvernightBuyAmount()` | double | Amount at which the quantity was bought in the previous session
**overnight_buy_quantity** | `getOvernightBuyQuantity()` | int32_t | Quantity bought in the previous session
**day_buy_quantity** | `getDayBuyQuantity()` | int32_t | Quantity bought during the day
**day_sell_value** | `getDaySellValue()` | double | Amount at which the quantity is sold during the day
**day_sell_price** | `getDaySellPrice()` | double | Average price at which the day quantity was sold
**overnight_sell_amount** | `getOvernightSellAmount()` | double | Amount at which the quantity was sold in the previous session
**overnight_sell_quantity** | `getOvernightSellQuantity()` | int32_t | Quantity sold short in the previous session
**day_sell_quantity** | `getDaySellQuantity()` | int32_t | Quantity sold during the day
**quantity** | `getQuantity()` | int32_t | Quantity left after nullifying Day and CF buy quantity towards Day and CF sell quantity
**last_price** | `getLastPrice()` | double | Last traded market price of the instrument
**unrealised** | `getUnrealised()` | double | Day PnL generated against open positions
**realised** | `getRealised()` | double | Day PnL generated against closed positions
**sell_value** | `getSellValue()` | double | Net value of the sold quantities
**trading_symbol** | `getTradingsymbol()` | utility::string_t | Shows the trading symbol of the instrument
**trading_symbol** | `getTradingSymbol()` | utility::string_t | Shows the trading symbol of the instrument
**close_price** | `getClosePrice()` | double | Closing price of the instrument from the last trading day
**buy_price** | `getBuyPrice()` | double | Average price at which quantities were bought
**sell_price** | `getSellPrice()` | double | Average price at which quantities were sold

Every property also has `set<Name>(value)`, `<name>IsSet()` and `unset<Name>()`.

[[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to README]](../README.md)
