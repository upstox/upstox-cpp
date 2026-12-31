# Upstox Developer API – Example Code

This folder contains **ready-to-use C++ samples** for the [Upstox API](https://upstox.com/developer/api-documentation/open-api). Each example shows how to call the API using the official Upstox C++ SDK.

## Why use these samples?

- **Quick start** — Copy-paste examples for common flows (login, orders, market data, portfolio).
- **Correct usage** — Request/response patterns, error handling, and API version usage as recommended by Upstox.
- **Reference** — See how to build `PlaceOrderRequest`, historical data params, and other API payloads.

Use these samples to build trading apps, dashboards, or integrations without guessing request shapes or SDK usage.

## Prerequisites

- **C++ compiler** (C++11 or later) and **CMake** 3.10+
- **SDK**: build this repository (see the [root README](../README.md)); include headers such as `#include "upstox_cpp/upstox.h"`, and link `upstox_cpp` (plus `upstox_cpp_feeder` for websocket samples)
- **Upstox developer account** and API credentials (client ID, client secret, redirect URI).
- **Access token** for authenticated APIs (obtain via [Login API](login/) samples).

For full setup, sandbox mode, and auth flow, see the main [Upstox C++ SDK README](../README.md) in the repo root.

## Folder structure

Samples are grouped by API area. Each `.md` file contains one or more complete C++ programs (`main()` included) you can compile after replacing placeholders like `{your_access_token}` and `{your_client_id}`.

Every program follows the same pattern: create a client with `upstox::client(token)`, construct the API class (`<Tag>Api api(client);`), call `api.<operation>(...).get()`, and print the returned model with `upstox::serializeJson(response->toJson())`. A failed call throws `ApiException`; the samples print its HTTP status (`e.error_code().value()`) and the error body from `e.getContent()`.

| Folder | Description |
|--------|-------------|
| [**login/**](login/) | Authentication: get token from auth code, access-token request, logout. |
| [**user/**](user/) | User profile, fund and margin details, IP management, kill switch. |
| [**orders/**](orders/) | Order lifecycle: place (single/multi, v2 & v3), modify, cancel, order book, order details, order history, trades, historical trades, exit all positions. |
| [**portfolio/**](portfolio/) | Positions, holdings, MTF positions, convert positions. |
| [**market-quote/**](market-quote/) | LTP, full market quotes (v2 & v3), OHLC (v2 & v3), option Greeks. |
| [**historical-data/**](historical-data/) | Historical and intraday candle data (v2 & v3). |
| [**option-chain/**](option-chain/) | Option contracts, put-call option chain. |
| [**expired-instruments/**](expired-instruments/) | Expiries, expired future/option contracts, expired historical candle data. |
| [**market-information/**](market-information/) | Exchange status, market timings, market holidays, OI, change in OI, PCR, max pain, FII, and DII. |
| [**smartlist/**](smartlist/) | Analytics-enriched smartlists for options, futures, and MTF stocks. |
| [**ipo/**](ipo/) | IPO listing (by status/issue type), IPO details by id, and IPO orders — apply, list, fetch by order id and cancel. |
| [**us-stocks/**](us-stocks/) | US stocks: place/cancel orders, order book and details, charge estimate and margin, funds, holdings, and US market status, holidays and timings. |
| [**gtt-orders/**](gtt-orders/) | Place, modify, cancel, and get details for GTT (Good Till Triggered) orders. |
| [**margins/**](margins/) | Margin details. |
| [**charges/**](charges/) | Brokerage details. |
| [**mutual-funds-api/**](mutual-funds-api/) | Mutual fund holdings, orders, order details, and SIPs. |
| [**payments-api/**](payments-api/) | Payin and payout history. |
| [**payout/**](payout/) | Payout history, payout modes, and initiate/modify/cancel payout. |
| [**news/**](news/) | News articles by instrument keys, positions, or holdings. |
| [**fundamentals/**](fundamentals/) | Company profile, balance sheet, cash flow, income statement, key ratios, share holdings, corporate actions, and competitors. |
| [**trade-profit-and-loss/**](trade-profit-and-loss/) | P&amp;L report, report metadata, trade charges. |
| [**strategies/**](strategies/) | Ready-to-run options strategy examples for Nifty 50 (bullish, bearish, neutral, others). |
| [**websocket/**](websocket/) | Live market data (`upstox::feeder::MarketDataStreamerV3`) and order/portfolio updates (`upstox::feeder::PortfolioDataStreamer`) over WebSocket. |

### Options Strategies

Each strategy program searches for the required Nifty 50 option legs using the Instruments API (`InstrumentsApi::searchInstrument`) and places market orders via the v3 Order API (`OrderV3Api::placeOrder`). Build them with `-DUPSTOX_BUILD_EXAMPLES=ON`; they read the token from `UPSTOX_ACCESS_TOKEN` and place real orders.

#### [Bullish](strategies/bullish/)

| File | Strategy | Legs |
|------|----------|------|
| [buy_call.cpp](strategies/bullish/code/buy_call.cpp) | [**Buy Call**](strategies/bullish/README.md#buy-call--codebuy_callcpp) | BUY ATM CE |
| [sell_put.cpp](strategies/bullish/code/sell_put.cpp) | [**Sell Put**](strategies/bullish/README.md#sell-put--codesell_putcpp) | SELL ATM PE |
| [bull_call_spread.cpp](strategies/bullish/code/bull_call_spread.cpp) | [**Bull Call Spread**](strategies/bullish/README.md#bull-call-spread--codebull_call_spreadcpp) | BUY ATM CE + SELL ATM+1 CE |
| [bull_put_spread.cpp](strategies/bullish/code/bull_put_spread.cpp) | [**Bull Put Spread**](strategies/bullish/README.md#bull-put-spread--codebull_put_spreadcpp) | SELL ATM PE + BUY ATM-1 PE |
| [bull_butterfly.cpp](strategies/bullish/code/bull_butterfly.cpp) | [**Bull Butterfly**](strategies/bullish/README.md#bull-butterfly--codebull_butterflycpp) | BUY ATM CE + SELL 2× ATM+1 CE + BUY ATM+2 CE |
| [bull_condor.cpp](strategies/bullish/code/bull_condor.cpp) | [**Bull Condor**](strategies/bullish/README.md#bull-condor--codebull_condorcpp) | BUY ATM CE + SELL ATM+1 CE + SELL ATM+2 CE + BUY ATM+3 CE |
| [long_calendar_call.cpp](strategies/bullish/code/long_calendar_call.cpp) | [**Long Calendar with Calls**](strategies/bullish/README.md#long-calendar-with-calls--codelong_calendar_callcpp) | SELL current-week ATM CE + BUY next-week ATM CE |
| [long_synthetic_future.cpp](strategies/bullish/code/long_synthetic_future.cpp) | [**Long Synthetic Future**](strategies/bullish/README.md#long-synthetic-future--codelong_synthetic_futurecpp) | BUY ATM CE + SELL ATM PE |
| [call_ratio_back_spread.cpp](strategies/bullish/code/call_ratio_back_spread.cpp) | [**Call Ratio Back Spread**](strategies/bullish/README.md#call-ratio-back-spread--codecall_ratio_back_spreadcpp) | SELL 1× ATM CE + BUY 2× ATM+1 CE |
| [range_forward.cpp](strategies/bullish/code/range_forward.cpp) | [**Range Forward**](strategies/bullish/README.md#range-forward--coderange_forwardcpp) | SELL ATM-1 PE + BUY ATM+1 CE |

#### [Bearish](strategies/bearish/)

| File | Strategy | Legs |
|------|----------|------|
| [buy_put.cpp](strategies/bearish/code/buy_put.cpp) | [**Buy Put**](strategies/bearish/README.md#buy-put--codebuy_putcpp) | BUY ATM PE |
| [sell_call.cpp](strategies/bearish/code/sell_call.cpp) | [**Sell Call**](strategies/bearish/README.md#sell-call--codesell_callcpp) | SELL ATM CE |
| [bear_call_spread.cpp](strategies/bearish/code/bear_call_spread.cpp) | [**Bear Call Spread**](strategies/bearish/README.md#bear-call-spread--codebear_call_spreadcpp) | SELL ATM CE + BUY ATM+1 CE |
| [bear_put_spread.cpp](strategies/bearish/code/bear_put_spread.cpp) | [**Bear Put Spread**](strategies/bearish/README.md#bear-put-spread--codebear_put_spreadcpp) | BUY ATM PE + SELL ATM-1 PE |
| [bear_butterfly.cpp](strategies/bearish/code/bear_butterfly.cpp) | [**Bear Butterfly**](strategies/bearish/README.md#bear-butterfly--codebear_butterflycpp) | BUY ATM PE + SELL 2× ATM-1 PE + BUY ATM-2 PE |
| [bear_condor.cpp](strategies/bearish/code/bear_condor.cpp) | [**Bear Condor**](strategies/bearish/README.md#bear-condor--codebear_condorcpp) | BUY ATM PE + SELL ATM-1 PE + SELL ATM-2 PE + BUY ATM-3 PE |
| [long_calendar_put.cpp](strategies/bearish/code/long_calendar_put.cpp) | [**Long Calendar with Puts**](strategies/bearish/README.md#long-calendar-with-puts--codelong_calendar_putcpp) | SELL current-week ATM PE + BUY next-week ATM PE |
| [short_synthetic_future.cpp](strategies/bearish/code/short_synthetic_future.cpp) | [**Short Synthetic Future**](strategies/bearish/README.md#short-synthetic-future--codeshort_synthetic_futurecpp) | SELL ATM CE + BUY ATM PE |
| [put_ratio_back_spread.cpp](strategies/bearish/code/put_ratio_back_spread.cpp) | [**Put Ratio Back Spread**](strategies/bearish/README.md#put-ratio-back-spread--codeput_ratio_back_spreadcpp) | SELL 1× ATM PE + BUY 2× ATM-1 PE |
| [risk_reversal.cpp](strategies/bearish/code/risk_reversal.cpp) | [**Risk Reversal**](strategies/bearish/README.md#risk-reversal--coderisk_reversalcpp) | SELL ATM+1 CE + BUY ATM-1 PE |

#### [Neutral](strategies/neutral/)

| File | Strategy | Legs |
|------|----------|------|
| [short_straddle.cpp](strategies/neutral/code/short_straddle.cpp) | [**Short Straddle**](strategies/neutral/README.md#short-straddle--codeshort_straddlecpp) | SELL ATM CE + SELL ATM PE |
| [short_strangle.cpp](strategies/neutral/code/short_strangle.cpp) | [**Short Strangle**](strategies/neutral/README.md#short-strangle--codeshort_stranglecpp) | SELL ATM+1 CE + SELL ATM-1 PE |
| [iron_butterfly.cpp](strategies/neutral/code/iron_butterfly.cpp) | [**Iron Butterfly**](strategies/neutral/README.md#iron-butterfly--codeiron_butterflycpp) | SELL ATM CE + SELL ATM PE + BUY ATM+2 CE + BUY ATM-2 PE |
| [batman.cpp](strategies/neutral/code/batman.cpp) | [**Batman**](strategies/neutral/README.md#batman--codebatmancpp) | BUY ATM CE + SELL 2× ATM+1 CE + BUY ATM+2 CE + BUY ATM PE + SELL 2× ATM-1 PE + BUY ATM-2 PE |
| [short_iron_condor.cpp](strategies/neutral/code/short_iron_condor.cpp) | [**Short Iron Condor**](strategies/neutral/README.md#short-iron-condor--codeshort_iron_condorcpp) | SELL ATM+1 CE + BUY ATM+2 CE + SELL ATM-1 PE + BUY ATM-2 PE |

#### [Others](strategies/others/)

| File | Strategy | Legs |
|------|----------|------|
| [long_straddle.cpp](strategies/others/code/long_straddle.cpp) | [**Long Straddle**](strategies/others/README.md#long-straddle--codelong_straddlecpp) | BUY ATM CE + BUY ATM PE |
| [long_strangle.cpp](strategies/others/code/long_strangle.cpp) | [**Long Strangle**](strategies/others/README.md#long-strangle--codelong_stranglecpp) | BUY ATM+1 CE + BUY ATM-1 PE |
| [call_ratio_spread.cpp](strategies/others/code/call_ratio_spread.cpp) | [**Call Ratio Spread**](strategies/others/README.md#call-ratio-spread--codecall_ratio_spreadcpp) | BUY 1× ATM CE + SELL 2× ATM+1 CE |
| [put_ratio_spread.cpp](strategies/others/code/put_ratio_spread.cpp) | [**Put Ratio Spread**](strategies/others/README.md#put-ratio-spread--codeput_ratio_spreadcpp) | BUY 1× ATM PE + SELL 2× ATM-1 PE |
| [long_iron_butterfly.cpp](strategies/others/code/long_iron_butterfly.cpp) | [**Long Iron Butterfly**](strategies/others/README.md#long-iron-butterfly--codelong_iron_butterflycpp) | BUY ATM CE + BUY ATM PE + SELL ATM+2 CE + SELL ATM-2 PE |
| [long_iron_condor.cpp](strategies/others/code/long_iron_condor.cpp) | [**Long Iron Condor**](strategies/others/README.md#long-iron-condor--codelong_iron_condorcpp) | BUY ATM+1 CE + SELL ATM+2 CE + BUY ATM-1 PE + SELL ATM-2 PE |
| [strip.cpp](strategies/others/code/strip.cpp) | [**Strip**](strategies/others/README.md#strip--codestripcpp) | BUY 1× ATM CE + BUY 2× ATM PE |
| [strap.cpp](strategies/others/code/strap.cpp) | [**Strap**](strategies/others/README.md#strap--codestrapcpp) | BUY 2× ATM CE + BUY 1× ATM PE |

## Documentation

- [Upstox API Documentation](https://upstox.com/developer/api-documentation)
- [Upstox C++ SDK API reference](../docs/API_REFERENCE.md)
