# C++ API reference for upstox_cpp

- Package version: 1.0.0
- API namespace: `upstox_client::api`
- Model namespace: `upstox_client::model`
- Headers: `#include "upstox_cpp/api/<Class>.h"` and `#include "upstox_cpp/model/<Model>.h"`

Every method returns a `pplx::task`; call `.get()` to wait for the result. Failed calls throw `upstox_client::api::ApiException`, whose `getContent()` holds the response body.

## Documentation for API Endpoints

All URIs are relative to *https://api.upstox.com*

Class | Method | HTTP request | Description
------------ | ------------- | ------------- | -------------
*ChargeApi* | [**getBrokerage**](ChargeApi.md#getbrokerage) | **GET** /v2/charges/brokerage | Brokerage details
*ChargeApi* | [**postMargin**](ChargeApi.md#postmargin) | **POST** /v2/charges/margin | Calculate Margin
*ExpiredInstrumentApi* | [**getExpiredFutureContracts**](ExpiredInstrumentApi.md#getexpiredfuturecontracts) | **GET** /v2/expired-instruments/future/contract | Expired instruments - Get future contracts
*ExpiredInstrumentApi* | [**getExpiredHistoricalCandleData**](ExpiredInstrumentApi.md#getexpiredhistoricalcandledata) | **GET** /v2/expired-instruments/historical-candle/{expired_instrument_key}/{interval}/{to_date}/{from_date} | Expired Historical candle data
*ExpiredInstrumentApi* | [**getExpiredOptionContracts**](ExpiredInstrumentApi.md#getexpiredoptioncontracts) | **GET** /v2/expired-instruments/option/contract | Get expired option contracts
*ExpiredInstrumentApi* | [**getExpiries**](ExpiredInstrumentApi.md#getexpiries) | **GET** /v2/expired-instruments/expiries | Expired instruments - Get expiries
*FundamentalsApi* | [**getBalanceSheet**](FundamentalsApi.md#getbalancesheet) | **GET** /v2/fundamentals/{isin}/balance-sheet | Get Balance Sheet
*FundamentalsApi* | [**getCashFlow**](FundamentalsApi.md#getcashflow) | **GET** /v2/fundamentals/{isin}/cash-flow | Get Cash Flow
*FundamentalsApi* | [**getCompanyProfile**](FundamentalsApi.md#getcompanyprofile) | **GET** /v2/fundamentals/{isin}/profile | Get Company Profile
*FundamentalsApi* | [**getCompetitors**](FundamentalsApi.md#getcompetitors) | **GET** /v2/fundamentals/{instrument_key}/competitors | Get Competitors
*FundamentalsApi* | [**getCorporateActions**](FundamentalsApi.md#getcorporateactions) | **GET** /v2/fundamentals/{isin}/corporate-actions | Get Corporate Actions
*FundamentalsApi* | [**getIncomeStatement**](FundamentalsApi.md#getincomestatement) | **GET** /v2/fundamentals/{isin}/income-statement | Get Income Statement
*FundamentalsApi* | [**getKeyRatios**](FundamentalsApi.md#getkeyratios) | **GET** /v2/fundamentals/{isin}/key-ratios | Get Key Ratios
*FundamentalsApi* | [**getShareHoldings**](FundamentalsApi.md#getshareholdings) | **GET** /v2/fundamentals/{isin}/share-holdings | Get Share Holdings
*HistoryApi* | [**getHistoricalCandleData**](HistoryApi.md#gethistoricalcandledata) | **GET** /v2/historical-candle/{instrumentKey}/{interval}/{to_date} | Historical candle data
*HistoryApi* | [**getHistoricalCandleDataRange**](HistoryApi.md#gethistoricalcandledatarange) | **GET** /v2/historical-candle/{instrumentKey}/{interval}/{to_date}/{from_date} | Historical candle data
*HistoryApi* | [**getIntraDayCandleData**](HistoryApi.md#getintradaycandledata) | **GET** /v2/historical-candle/intraday/{instrumentKey}/{interval} | Intra day candle data
*HistoryV3Api* | [**getHistoricalCandleDataRange**](HistoryV3Api.md#gethistoricalcandledatarange) | **GET** /v3/historical-candle/{instrumentKey}/{unit}/{interval}/{to_date}/{from_date} | Historical candle data
*HistoryV3Api* | [**getHistoricalCandleData**](HistoryV3Api.md#gethistoricalcandledata) | **GET** /v3/historical-candle/{instrumentKey}/{unit}/{interval}/{to_date} | Historical candle data
*HistoryV3Api* | [**getIntraDayCandleData**](HistoryV3Api.md#getintradaycandledata) | **GET** /v3/historical-candle/intraday/{instrumentKey}/{unit}/{interval} | Intra day candle data
*IPOApi* | [**applyForIpo**](IPOApi.md#applyforipo) | **POST** /v2/ipos/orders | Apply for IPO
*IPOApi* | [**cancelIpoOrder**](IPOApi.md#cancelipoorder) | **DELETE** /v2/ipos/orders/{order_id} | Cancel IPO Order
*IPOApi* | [**getIpoDetails**](IPOApi.md#getipodetails) | **GET** /v2/ipos/{id} | Get IPO Details
*IPOApi* | [**getIpoListing**](IPOApi.md#getipolisting) | **GET** /v2/ipos | Get IPO Listing
*IPOApi* | [**getIpoOrderById**](IPOApi.md#getipoorderbyid) | **GET** /v2/ipos/orders/{order_id} | Get IPO Order
*IPOApi* | [**getIpoOrders**](IPOApi.md#getipoorders) | **GET** /v2/ipos/orders | Get IPO Orders
*InstrumentsApi* | [**searchInstrument**](InstrumentsApi.md#searchinstrument) | **GET** /v2/instruments/search | Search instruments
*LoginApi* | [**authorize**](LoginApi.md#authorize) | **GET** /v2/login/authorization/dialog | Authorize API
*LoginApi* | [**generateTokenViaTotpAndPin**](LoginApi.md#generatetokenviatotpandpin) | **POST** /v2/totp-login/authorization/token | Generate token using TOTP and PIN
*LoginApi* | [**initTokenRequestForIndieUser**](LoginApi.md#inittokenrequestforindieuser) | **POST** /v3/login/auth/token/request/{client_id} | Init token API
*LoginApi* | [**logout**](LoginApi.md#logout) | **DELETE** /v2/logout | Logout
*LoginApi* | [**token**](LoginApi.md#token) | **POST** /v2/login/authorization/token | Get token API
*MarketApi* | [**getChangeOiData**](MarketApi.md#getchangeoidata) | **GET** /v2/market/change-oi | Get Change in OI Data
*MarketApi* | [**getDiiData**](MarketApi.md#getdiidata) | **GET** /v2/market/dii | Get DII Data
*MarketApi* | [**getFiiData**](MarketApi.md#getfiidata) | **GET** /v2/market/fii | Get FII Data
*MarketApi* | [**getMaxPainData**](MarketApi.md#getmaxpaindata) | **GET** /v2/market/max-pain | Get Max Pain Data
*MarketApi* | [**getOiData**](MarketApi.md#getoidata) | **GET** /v2/market/oi | Get OI Data
*MarketApi* | [**getPcrData**](MarketApi.md#getpcrdata) | **GET** /v2/market/pcr | Get PCR Data
*MarketApi* | [**getSmartlistFutures**](MarketApi.md#getsmartlistfutures) | **GET** /v2/market/smartlist/futures | Get Smartlist Futures
*MarketApi* | [**getSmartlistMtf**](MarketApi.md#getsmartlistmtf) | **GET** /v2/market/smartlist/mtf | Get Smartlist MTF
*MarketApi* | [**getSmartlistOptions**](MarketApi.md#getsmartlistoptions) | **GET** /v2/market/smartlist/options | Get Smartlist Options
*MarketHolidaysAndTimingsApi* | [**getExchangeTimings**](MarketHolidaysAndTimingsApi.md#getexchangetimings) | **GET** /v2/market/timings/{date} | Get Exchange Timings on particular date
*MarketHolidaysAndTimingsApi* | [**getHoliday**](MarketHolidaysAndTimingsApi.md#getholiday) | **GET** /v2/market/holidays/{date} | Get Holiday on particular date
*MarketHolidaysAndTimingsApi* | [**getHolidays**](MarketHolidaysAndTimingsApi.md#getholidays) | **GET** /v2/market/holidays | Get Holiday list of current year
*MarketHolidaysAndTimingsApi* | [**getMarketStatus**](MarketHolidaysAndTimingsApi.md#getmarketstatus) | **GET** /v2/market/status/{exchange} | Get Market status for particular exchange
*MarketQuoteApi* | [**getFullMarketQuote**](MarketQuoteApi.md#getfullmarketquote) | **GET** /v2/market-quote/quotes | Market quotes and instruments - Full market quotes
*MarketQuoteApi* | [**getMarketQuoteOHLC**](MarketQuoteApi.md#getmarketquoteohlc) | **GET** /v2/market-quote/ohlc | Market quotes and instruments - OHLC quotes
*MarketQuoteApi* | [**ltp**](MarketQuoteApi.md#ltp) | **GET** /v2/market-quote/ltp | Market quotes and instruments - LTP quotes.
*MarketQuoteV3Api* | [**getFullMarketQuoteV3**](MarketQuoteV3Api.md#getfullmarketquotev3) | **GET** /v3/market-quote/quotes | Market quotes and instruments - Full market quotes
*MarketQuoteV3Api* | [**getLtp**](MarketQuoteV3Api.md#getltp) | **GET** /v3/market-quote/ltp | Market quotes and instruments - LTP quotes.
*MarketQuoteV3Api* | [**getMarketQuoteOHLC**](MarketQuoteV3Api.md#getmarketquoteohlc) | **GET** /v3/market-quote/ohlc | Market quotes and instruments - OHLC quotes
*MarketQuoteV3Api* | [**getMarketQuoteOptionGreek**](MarketQuoteV3Api.md#getmarketquoteoptiongreek) | **GET** /v3/market-quote/option-greek | Market quotes and instruments - Option Greek
*MutualFundApi* | [**getMutualFundHoldings**](MutualFundApi.md#getmutualfundholdings) | **GET** /v2/mf/holdings | Get mutual fund holdings
*MutualFundApi* | [**getMutualFundOrder**](MutualFundApi.md#getmutualfundorder) | **GET** /v2/mf/orders/{order_id} | Get mutual fund order by id
*MutualFundApi* | [**getMutualFundOrders**](MutualFundApi.md#getmutualfundorders) | **GET** /v2/mf/orders | Get mutual fund orders
*MutualFundApi* | [**getMutualFundSips**](MutualFundApi.md#getmutualfundsips) | **GET** /v2/mf/sips | Get mutual fund SIPs
*NewsApi* | [**getNews**](NewsApi.md#getnews) | **GET** /v2/news | Get News
*OptionsApi* | [**getOptionContracts**](OptionsApi.md#getoptioncontracts) | **GET** /v2/option/contract | Get option contracts
*OptionsApi* | [**getPutCallOptionChain**](OptionsApi.md#getputcalloptionchain) | **GET** /v2/option/chain | Get option chain
*OrderApi* | [**cancelMultiOrder**](OrderApi.md#cancelmultiorder) | **DELETE** /v2/order/multi/cancel | Cancel multi order
*OrderApi* | [**cancelOrder**](OrderApi.md#cancelorder) | **DELETE** /v2/order/cancel | Cancel order
*OrderApi* | [**exitPositions**](OrderApi.md#exitpositions) | **POST** /v2/order/positions/exit | Exit all positions
*OrderApi* | [**getOrderBook**](OrderApi.md#getorderbook) | **GET** /v2/order/retrieve-all | Get order book
*OrderApi* | [**getOrderDetails**](OrderApi.md#getorderdetails) | **GET** /v2/order/history | Get order history
*OrderApi* | [**getOrderStatus**](OrderApi.md#getorderstatus) | **GET** /v2/order/details | Get order details
*OrderApi* | [**getTradeHistory**](OrderApi.md#gettradehistory) | **GET** /v2/order/trades/get-trades-for-day | Get trades
*OrderApi* | [**getTradesByOrder**](OrderApi.md#gettradesbyorder) | **GET** /v2/order/trades | Get trades for order
*OrderApi* | [**modifyOrder**](OrderApi.md#modifyorder) | **PUT** /v2/order/modify | Modify order
*OrderApi* | [**placeMultiOrder**](OrderApi.md#placemultiorder) | **POST** /v2/order/multi/place | Place multi order
*OrderApi* | [**placeOrder**](OrderApi.md#placeorder) | **POST** /v2/order/place | Place order
*OrderV3Api* | [**cancelGTTOrder**](OrderV3Api.md#cancelgttorder) | **DELETE** /v3/order/gtt/cancel | Cancel GTT order
*OrderV3Api* | [**cancelOrder**](OrderV3Api.md#cancelorder) | **DELETE** /v3/order/cancel | 
*OrderV3Api* | [**getGttOrderDetails**](OrderV3Api.md#getgttorderdetails) | **GET** /v3/order/gtt | Get GTT order details
*OrderV3Api* | [**modifyGTTOrder**](OrderV3Api.md#modifygttorder) | **PUT** /v3/order/gtt/modify | Modify GTT order
*OrderV3Api* | [**modifyOrder**](OrderV3Api.md#modifyorder) | **PUT** /v3/order/modify | 
*OrderV3Api* | [**placeGTTOrder**](OrderV3Api.md#placegttorder) | **POST** /v3/order/gtt/place | Place GTT order
*OrderV3Api* | [**placeOrder**](OrderV3Api.md#placeorder) | **POST** /v3/order/place | 
*PortfolioApi* | [**convertPositions**](PortfolioApi.md#convertpositions) | **PUT** /v2/portfolio/convert-position | Convert Positions
*PortfolioApi* | [**getHoldings**](PortfolioApi.md#getholdings) | **GET** /v2/portfolio/long-term-holdings | Get Holdings
*PortfolioApi* | [**getMtfPositions**](PortfolioApi.md#getmtfpositions) | **GET** /v3/portfolio/mtf-positions | Get MTF positions
*PortfolioApi* | [**getPositions**](PortfolioApi.md#getpositions) | **GET** /v2/portfolio/short-term-positions | Get Positions
*PostTradeApi* | [**getTradesByDateRange**](PostTradeApi.md#gettradesbydaterange) | **GET** /v2/charges/historical-trades | Get historical trades
*TradeProfitAndLossApi* | [**getProfitAndLossCharges**](TradeProfitAndLossApi.md#getprofitandlosscharges) | **GET** /v2/trade/profit-loss/charges | Get profit and loss on trades
*TradeProfitAndLossApi* | [**getTradeWiseProfitAndLossData**](TradeProfitAndLossApi.md#gettradewiseprofitandlossdata) | **GET** /v2/trade/profit-loss/data | Get Trade-wise Profit and Loss Report Data
*TradeProfitAndLossApi* | [**getTradeWiseProfitAndLossMetaData**](TradeProfitAndLossApi.md#gettradewiseprofitandlossmetadata) | **GET** /v2/trade/profit-loss/metadata | Get profit and loss meta data on trades
*USMarketHolidaysAndTimingsApi* | [**getUsExchangeTimings**](USMarketHolidaysAndTimingsApi.md#getusexchangetimings) | **GET** /v2/us/market/timings/{date} | Get US market timings on a date
*USMarketHolidaysAndTimingsApi* | [**getUsHoliday**](USMarketHolidaysAndTimingsApi.md#getusholiday) | **GET** /v2/us/market/holidays/{date} | Get US market holiday on a date
*USMarketHolidaysAndTimingsApi* | [**getUsHolidays**](USMarketHolidaysAndTimingsApi.md#getusholidays) | **GET** /v2/us/market/holidays | Get US market holidays
*USMarketHolidaysAndTimingsApi* | [**getUsMarketStatus**](USMarketHolidaysAndTimingsApi.md#getusmarketstatus) | **GET** /v2/us/market/status | Get US market status
*USStocksChargesApi* | [**calculateUsMargin**](USStocksChargesApi.md#calculateusmargin) | **POST** /v2/us/charges/margin | Calculate US stocks margin
*USStocksFundsApi* | [**getUsFunds**](USStocksFundsApi.md#getusfunds) | **GET** /v2/us/funds | Get US stocks funds
*USStocksOrderApi* | [**cancelUsOrder**](USStocksOrderApi.md#cancelusorder) | **DELETE** /v2/us/order/cancel | Cancel US stocks order
*USStocksOrderApi* | [**estimateUsOrder**](USStocksOrderApi.md#estimateusorder) | **POST** /v2/us/order/estimate | Estimate US stocks order charges
*USStocksOrderApi* | [**getUsOrderBook**](USStocksOrderApi.md#getusorderbook) | **GET** /v2/us/order/retrieve-all | Get US stocks order book
*USStocksOrderApi* | [**getUsOrderDetails**](USStocksOrderApi.md#getusorderdetails) | **GET** /v2/us/order/details | Get US stocks order details
*USStocksOrderApi* | [**placeUsOrder**](USStocksOrderApi.md#placeusorder) | **POST** /v2/us/order/place | Place US stocks order
*USStocksPortfolioApi* | [**getUsHoldings**](USStocksPortfolioApi.md#getusholdings) | **GET** /v2/us/portfolio/holdings | Get US stocks holdings
*UserApi* | [**cancelPayout**](UserApi.md#cancelpayout) | **DELETE** /v2/user/payments/payout/{transaction_id} | 
*UserApi* | [**getKillSwitch**](UserApi.md#getkillswitch) | **GET** /v2/user/kill-switch | Get kill switch status
*UserApi* | [**getPayinHistory**](UserApi.md#getpayinhistory) | **GET** /v2/user/payments/payin | 
*UserApi* | [**getPayoutHistory**](UserApi.md#getpayouthistory) | **GET** /v2/user/payments/payout | 
*UserApi* | [**getPayoutModes**](UserApi.md#getpayoutmodes) | **GET** /v2/user/payments/payout/modes | 
*UserApi* | [**getProfile**](UserApi.md#getprofile) | **GET** /v2/user/profile | Get profile
*UserApi* | [**getUserFundMargin**](UserApi.md#getuserfundmargin) | **GET** /v2/user/get-funds-and-margin | Get User Fund And Margin
*UserApi* | [**getUserFundMarginV3**](UserApi.md#getuserfundmarginv3) | **GET** /v3/user/get-funds-and-margin | Get User Fund And Margin
*UserApi* | [**getUserIps**](UserApi.md#getuserips) | **GET** /v2/user/ip | 
*UserApi* | [**initiatePayout**](UserApi.md#initiatepayout) | **POST** /v2/user/payments/payout | 
*UserApi* | [**modifyPayout**](UserApi.md#modifypayout) | **PUT** /v2/user/payments/payout/{transaction_id} | 
*UserApi* | [**updateKillSwitch**](UserApi.md#updatekillswitch) | **POST** /v2/user/kill-switch | Update kill switch
*UserApi* | [**updateUserIp**](UserApi.md#updateuserip) | **PUT** /v2/user/ip | 
*WebsocketApi* | [**getMarketDataFeed**](WebsocketApi.md#getmarketdatafeed) | **GET** /v2/feed/market-data-feed | Market Data Feed
*WebsocketApi* | [**getMarketDataFeedAuthorize**](WebsocketApi.md#getmarketdatafeedauthorize) | **GET** /v2/feed/market-data-feed/authorize | Market Data Feed Authorize
*WebsocketApi* | [**getMarketDataFeedAuthorizeV3**](WebsocketApi.md#getmarketdatafeedauthorizev3) | **GET** /v3/feed/market-data-feed/authorize | Market Data Feed Authorize (V3)
*WebsocketApi* | [**getMarketDataFeedV3**](WebsocketApi.md#getmarketdatafeedv3) | **GET** /v3/feed/market-data-feed | Market Data Feed (V3)
*WebsocketApi* | [**getPortfolioStreamFeed**](WebsocketApi.md#getportfoliostreamfeed) | **GET** /v2/feed/portfolio-stream-feed | Portfolio Stream Feed
*WebsocketApi* | [**getPortfolioStreamFeedAuthorize**](WebsocketApi.md#getportfoliostreamfeedauthorize) | **GET** /v2/feed/portfolio-stream-feed/authorize | Portfolio Stream Feed Authorize


## Documentation for Models

- [AnalyticsData](AnalyticsData.md)
- [AnalyticsResponse](AnalyticsResponse.md)
- [ApiGatewayErrorResponse](ApiGatewayErrorResponse.md)
- [AvailableToTrade](AvailableToTrade.md)
- [BalanceSheetData](BalanceSheetData.md)
- [BalanceSheetHistoryItem](BalanceSheetHistoryItem.md)
- [BalanceSheetResponse](BalanceSheetResponse.md)
- [BatchExecutionSummary](BatchExecutionSummary.md)
- [BrokerageData](BrokerageData.md)
- [BrokerageTaxes](BrokerageTaxes.md)
- [BrokerageWrapperData](BrokerageWrapperData.md)
- [CancelOrExitMultiOrderData](CancelOrExitMultiOrderData.md)
- [CancelOrExitMultiOrderResponse](CancelOrExitMultiOrderResponse.md)
- [CancelOrExitOrderErrorData](CancelOrExitOrderErrorData.md)
- [CancelOrderData](CancelOrderData.md)
- [CancelOrderResponse](CancelOrderResponse.md)
- [CancelOrderV3Response](CancelOrderV3Response.md)
- [CasEligibleStatusData](CasEligibleStatusData.md)
- [CashAvailableToTrade](CashAvailableToTrade.md)
- [CashBreakdown](CashBreakdown.md)
- [CashFlowData](CashFlowData.md)
- [CashFlowEntry](CashFlowEntry.md)
- [CashFlowResponse](CashFlowResponse.md)
- [CashMarginUsed](CashMarginUsed.md)
- [CashUnavailableToTrade](CashUnavailableToTrade.md)
- [CompanyProfileData](CompanyProfileData.md)
- [CompanyProfileResponse](CompanyProfileResponse.md)
- [CompetitorData](CompetitorData.md)
- [CompetitorsResponse](CompetitorsResponse.md)
- [ConvertPositionData](ConvertPositionData.md)
- [ConvertPositionRequest](ConvertPositionRequest.md)
- [ConvertPositionResponse](ConvertPositionResponse.md)
- [CorporateActionData](CorporateActionData.md)
- [CorporateActionEventDetail](CorporateActionEventDetail.md)
- [CorporateActionsResponse](CorporateActionsResponse.md)
- [DeliveryMargin](DeliveryMargin.md)
- [Depth](Depth.md)
- [DepthMap](DepthMap.md)
- [DpPlan](DpPlan.md)
- [ExchangeTimingData](ExchangeTimingData.md)
- [ExpiredFutureData](ExpiredFutureData.md)
- [FamilyMemberData](FamilyMemberData.md)
- [FinancialStatementEntry](FinancialStatementEntry.md)
- [GetBrokerageResponse](GetBrokerageResponse.md)
- [GetExchangeTimingResponse](GetExchangeTimingResponse.md)
- [GetExpiredFuturesContractResponse](GetExpiredFuturesContractResponse.md)
- [GetExpiriesResponse](GetExpiriesResponse.md)
- [GetFullMarketQuoteResponse](GetFullMarketQuoteResponse.md)
- [GetFullMarketQuoteResponseV3](GetFullMarketQuoteResponseV3.md)
- [GetGttOrderResponse](GetGttOrderResponse.md)
- [GetHistoricalCandleResponse](GetHistoricalCandleResponse.md)
- [GetHoldingsResponse](GetHoldingsResponse.md)
- [GetHolidayResponse](GetHolidayResponse.md)
- [GetIntraDayCandleResponse](GetIntraDayCandleResponse.md)
- [GetMarketQuoteLastTradedPriceResponse](GetMarketQuoteLastTradedPriceResponse.md)
- [GetMarketQuoteLastTradedPriceResponseV3](GetMarketQuoteLastTradedPriceResponseV3.md)
- [GetMarketQuoteOHLCResponse](GetMarketQuoteOHLCResponse.md)
- [GetMarketQuoteOHLCResponseV3](GetMarketQuoteOHLCResponseV3.md)
- [GetMarketQuoteOptionGreekResponseV3](GetMarketQuoteOptionGreekResponseV3.md)
- [GetMarketStatusResponse](GetMarketStatusResponse.md)
- [GetMutualFundHoldingsResponse](GetMutualFundHoldingsResponse.md)
- [GetMutualFundOrderDetailsResponse](GetMutualFundOrderDetailsResponse.md)
- [GetMutualFundOrdersResponse](GetMutualFundOrdersResponse.md)
- [GetMutualFundSipsResponse](GetMutualFundSipsResponse.md)
- [GetNewsResponse](GetNewsResponse.md)
- [GetOptionChainResponse](GetOptionChainResponse.md)
- [GetOptionContractResponse](GetOptionContractResponse.md)
- [GetOrderBookResponse](GetOrderBookResponse.md)
- [GetOrderDetailsResponse](GetOrderDetailsResponse.md)
- [GetOrderResponse](GetOrderResponse.md)
- [GetPositionResponse](GetPositionResponse.md)
- [GetProfileResponse](GetProfileResponse.md)
- [GetProfitAndLossChargesResponse](GetProfitAndLossChargesResponse.md)
- [GetTradeResponse](GetTradeResponse.md)
- [GetTradeWiseProfitAndLossDataResponse](GetTradeWiseProfitAndLossDataResponse.md)
- [GetTradeWiseProfitAndLossMetaDataResponse](GetTradeWiseProfitAndLossMetaDataResponse.md)
- [GetUsExchangeTimingResponse](GetUsExchangeTimingResponse.md)
- [GetUsHolidayResponse](GetUsHolidayResponse.md)
- [GetUserFundMarginResponse](GetUserFundMarginResponse.md)
- [GetUserFundMarginV3Response](GetUserFundMarginV3Response.md)
- [GttCancelOrderRequest](GttCancelOrderRequest.md)
- [GttModifyOrderRequest](GttModifyOrderRequest.md)
- [GttOrderData](GttOrderData.md)
- [GttOrderDetails](GttOrderDetails.md)
- [GttPlaceOrderRequest](GttPlaceOrderRequest.md)
- [GttRule](GttRule.md)
- [GttTriggerOrderResponse](GttTriggerOrderResponse.md)
- [HistoricalCandleData](HistoricalCandleData.md)
- [HistoryItem](HistoryItem.md)
- [HoldingsData](HoldingsData.md)
- [HolidayData](HolidayData.md)
- [IncomeStatementData](IncomeStatementData.md)
- [IncomeStatementEntry](IncomeStatementEntry.md)
- [IncomeStatementResponse](IncomeStatementResponse.md)
- [IndieUserInitTokenData](IndieUserInitTokenData.md)
- [IndieUserInitTokenResponse](IndieUserInitTokenResponse.md)
- [IndieUserTokenRequest](IndieUserTokenRequest.md)
- [InitiatePayoutRequest](InitiatePayoutRequest.md)
- [Instrument](Instrument.md)
- [InstrumentData](InstrumentData.md)
- [IntraDayCandleData](IntraDayCandleData.md)
- [IpoApplyData](IpoApplyData.md)
- [IpoApplyRequest](IpoApplyRequest.md)
- [IpoApplyResponse](IpoApplyResponse.md)
- [IpoBidRequest](IpoBidRequest.md)
- [IpoCancelData](IpoCancelData.md)
- [IpoCancelResponse](IpoCancelResponse.md)
- [IpoDetailsData](IpoDetailsData.md)
- [IpoDetailsResponse](IpoDetailsResponse.md)
- [IpoInvestorType](IpoInvestorType.md)
- [IpoListingData](IpoListingData.md)
- [IpoListingResponse](IpoListingResponse.md)
- [IpoMetaData](IpoMetaData.md)
- [IpoOrderBid](IpoOrderBid.md)
- [IpoOrderData](IpoOrderData.md)
- [IpoOrderDetailResponse](IpoOrderDetailResponse.md)
- [IpoOrderResponse](IpoOrderResponse.md)
- [IpoRegistrarInfo](IpoRegistrarInfo.md)
- [IpoTimeline](IpoTimeline.md)
- [KeyRatioData](KeyRatioData.md)
- [KeyRatiosResponse](KeyRatiosResponse.md)
- [KillSwitchResponse](KillSwitchResponse.md)
- [KillSwitchSegmentData](KillSwitchSegmentData.md)
- [KillSwitchSegmentUpdateRequest](KillSwitchSegmentUpdateRequest.md)
- [LogoutResponse](LogoutResponse.md)
- [Loss](Loss.md)
- [Margin](Margin.md)
- [MarginData](MarginData.md)
- [MarginFromPledge](MarginFromPledge.md)
- [MarginRequest](MarginRequest.md)
- [MarketData](MarketData.md)
- [MarketQuoteOHLC](MarketQuoteOHLC.md)
- [MarketQuoteOHLCV3](MarketQuoteOHLCV3.md)
- [MarketQuoteOptionGreekV3](MarketQuoteOptionGreekV3.md)
- [MarketQuoteSymbol](MarketQuoteSymbol.md)
- [MarketQuoteSymbolLtp](MarketQuoteSymbolLtp.md)
- [MarketQuoteSymbolLtpV3](MarketQuoteSymbolLtpV3.md)
- [MarketQuoteSymbolV3](MarketQuoteSymbolV3.md)
- [MarketStatusData](MarketStatusData.md)
- [ModifyOrderData](ModifyOrderData.md)
- [ModifyOrderRequest](ModifyOrderRequest.md)
- [ModifyOrderResponse](ModifyOrderResponse.md)
- [ModifyOrderV3Response](ModifyOrderV3Response.md)
- [ModifyPayoutRequest](ModifyPayoutRequest.md)
- [MultiOrderData](MultiOrderData.md)
- [MultiOrderError](MultiOrderError.md)
- [MultiOrderRequest](MultiOrderRequest.md)
- [MultiOrderResponse](MultiOrderResponse.md)
- [MultiOrderSummary](MultiOrderSummary.md)
- [MultiOrderV3Data](MultiOrderV3Data.md)
- [MutualFundHoldingData](MutualFundHoldingData.md)
- [MutualFundMetaData](MutualFundMetaData.md)
- [MutualFundOrderData](MutualFundOrderData.md)
- [MutualFundSipData](MutualFundSipData.md)
- [NewsItemData](NewsItemData.md)
- [NewsResponseMetaData](NewsResponseMetaData.md)
- [NewsResponsePageData](NewsResponsePageData.md)
- [OAuthClientException](OAuthClientException.md)
- [OAuthClientException_cause](OAuthClientException_cause.md)
- [OAuthClientException_cause_stackTrace_inner](OAuthClientException_cause_stackTrace_inner.md)
- [Ohlc](Ohlc.md)
- [OhlcV3](OhlcV3.md)
- [OptionStrikeData](OptionStrikeData.md)
- [OrderBookData](OrderBookData.md)
- [OrderData](OrderData.md)
- [OrderMetadata](OrderMetadata.md)
- [OtherTaxes](OtherTaxes.md)
- [Pagination](Pagination.md)
- [PaymentHistoryData](PaymentHistoryData.md)
- [PaymentHistoryResponse](PaymentHistoryResponse.md)
- [PayoutDetails](PayoutDetails.md)
- [PayoutDetailsResponse](PayoutDetailsResponse.md)
- [PayoutModesResponse](PayoutModesResponse.md)
- [PlaceOrderData](PlaceOrderData.md)
- [PlaceOrderRequest](PlaceOrderRequest.md)
- [PlaceOrderResponse](PlaceOrderResponse.md)
- [PlaceOrderV3Request](PlaceOrderV3Request.md)
- [PlaceOrderV3Response](PlaceOrderV3Response.md)
- [PledgeAvailableToTrade](PledgeAvailableToTrade.md)
- [PledgeMarginUsed](PledgeMarginUsed.md)
- [PledgeUnavailableToTrade](PledgeUnavailableToTrade.md)
- [PositionData](PositionData.md)
- [PostMarginResponse](PostMarginResponse.md)
- [Problem](Problem.md)
- [ProfileData](ProfileData.md)
- [ProfitAndLossChargesData](ProfitAndLossChargesData.md)
- [ProfitAndLossChargesTaxes](ProfitAndLossChargesTaxes.md)
- [ProfitAndLossChargesWrapperData](ProfitAndLossChargesWrapperData.md)
- [ProfitAndLossMetaData](ProfitAndLossMetaData.md)
- [ProfitAndLossMetaDataWrapper](ProfitAndLossMetaDataWrapper.md)
- [ProfitAndLossOtherChargesTaxes](ProfitAndLossOtherChargesTaxes.md)
- [PutCallOptionChainData](PutCallOptionChainData.md)
- [Rule](Rule.md)
- [SearchInstrumentResponse](SearchInstrumentResponse.md)
- [SearchMetaData](SearchMetaData.md)
- [SectorMarketCapAmount](SectorMarketCapAmount.md)
- [ShareHoldingData](ShareHoldingData.md)
- [ShareHoldingsResponse](ShareHoldingsResponse.md)
- [StaticIpUndertakingSummary](StaticIpUndertakingSummary.md)
- [TokenResponse](TokenResponse.md)
- [TotpPinTokenRequest](TotpPinTokenRequest.md)
- [TradeData](TradeData.md)
- [TradeHistoryResponse](TradeHistoryResponse.md)
- [TradeHistoryResponseMetaData](TradeHistoryResponseMetaData.md)
- [TradeHistoryResponsePageData](TradeHistoryResponsePageData.md)
- [TradeHistoryResponseTradeData](TradeHistoryResponseTradeData.md)
- [TradeWiseMetaData](TradeWiseMetaData.md)
- [TradeWiseProfitAndLossData](TradeWiseProfitAndLossData.md)
- [UnavailableToTrade](UnavailableToTrade.md)
- [UnsettledProfit](UnsettledProfit.md)
- [UpdateUserIpRequest](UpdateUserIpRequest.md)
- [UsExchangeTimingData](UsExchangeTimingData.md)
- [UsFundsData](UsFundsData.md)
- [UsFundsResponse](UsFundsResponse.md)
- [UsHoldingData](UsHoldingData.md)
- [UsHoldingsResponse](UsHoldingsResponse.md)
- [UsHolidayData](UsHolidayData.md)
- [UsMarginData](UsMarginData.md)
- [UsMarginRequest](UsMarginRequest.md)
- [UsMarginResponse](UsMarginResponse.md)
- [UsOrderBookData](UsOrderBookData.md)
- [UsOrderBookResponse](UsOrderBookResponse.md)
- [UsOrderData](UsOrderData.md)
- [UsOrderDetailsResponse](UsOrderDetailsResponse.md)
- [UsOrderEstimateData](UsOrderEstimateData.md)
- [UsOrderEstimateRequest](UsOrderEstimateRequest.md)
- [UsOrderEstimateResponse](UsOrderEstimateResponse.md)
- [UsOrderMargin](UsOrderMargin.md)
- [UsOrderResponse](UsOrderResponse.md)
- [UsPlaceOrderRequest](UsPlaceOrderRequest.md)
- [UserFundMarginData](UserFundMarginData.md)
- [UserFundMarginV3Data](UserFundMarginV3Data.md)
- [UserIpResponse](UserIpResponse.md)
- [UserIpResponseData](UserIpResponseData.md)
- [WebsocketAuthRedirectResponse](WebsocketAuthRedirectResponse.md)
- [WebsocketAuthRedirectResponseData](WebsocketAuthRedirectResponseData.md)
