# upstox_client::api::MarketQuoteApi

All URIs are relative to *https://api.upstox.com*

Method | HTTP request | Description
------------- | ------------- | -------------
[**getFullMarketQuote**](MarketQuoteApi.md#getfullmarketquote) | **GET** /v2/market-quote/quotes | Market quotes and instruments - Full market quotes
[**getMarketQuoteOHLC**](MarketQuoteApi.md#getmarketquoteohlc) | **GET** /v2/market-quote/ohlc | Market quotes and instruments - OHLC quotes
[**ltp**](MarketQuoteApi.md#ltp) | **GET** /v2/market-quote/ltp | Market quotes and instruments - LTP quotes.


## getFullMarketQuote

> std::shared_ptr&lt;GetFullMarketQuoteResponse&gt; getFullMarketQuote(symbol, instrumentKey)

Market quotes and instruments - Full market quotes

This API provides the functionality to retrieve the full market quotes for one or more instruments.This API returns the complete market data snapshot of up to 500 instruments in one go.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/MarketQuoteApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    MarketQuoteApi api(client);
    boost::optional<utility::string_t> symbol = utility::conversions::to_string_t("symbol_example");
    boost::optional<utility::string_t> instrumentKey = utility::conversions::to_string_t("instrumentKey_example");

    // Market quotes and instruments - Full market quotes
    try {
        auto response = api.getFullMarketQuote(symbol, instrumentKey).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling MarketQuoteApi->getFullMarketQuote: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**symbol** | boost::optional&lt;utility::string_t&gt; | Comma separated list of symbols | [optional] pass `boost::none` to omit
**instrumentKey** | boost::optional&lt;utility::string_t&gt; | Comma separated list of instrument keys | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[GetFullMarketQuoteResponse](GetFullMarketQuoteResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getMarketQuoteOHLC

> std::shared_ptr&lt;GetMarketQuoteOHLCResponse&gt; getMarketQuoteOHLC(interval, symbol, instrumentKey)

Market quotes and instruments - OHLC quotes

This API provides the functionality to retrieve the OHLC quotes for one or more instruments.This API returns the OHLC snapshots of up to 1000 instruments in one go.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/MarketQuoteApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    MarketQuoteApi api(client);
    utility::string_t interval = utility::conversions::to_string_t("interval_example");
    boost::optional<utility::string_t> symbol = utility::conversions::to_string_t("symbol_example");
    boost::optional<utility::string_t> instrumentKey = utility::conversions::to_string_t("instrumentKey_example");

    // Market quotes and instruments - OHLC quotes
    try {
        auto response = api.getMarketQuoteOHLC(interval, symbol, instrumentKey).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling MarketQuoteApi->getMarketQuoteOHLC: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**interval** | utility::string_t | Interval to get ohlc data | [required]
**symbol** | boost::optional&lt;utility::string_t&gt; | Comma separated list of symbols | [optional] pass `boost::none` to omit
**instrumentKey** | boost::optional&lt;utility::string_t&gt; | Comma separated list of instrument keys | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[GetMarketQuoteOHLCResponse](GetMarketQuoteOHLCResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## ltp

> std::shared_ptr&lt;GetMarketQuoteLastTradedPriceResponse&gt; ltp(symbol, instrumentKey)

Market quotes and instruments - LTP quotes.

This API provides the functionality to retrieve the LTP quotes for one or more instruments.This API returns the LTPs of up to 1000 instruments in one go.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/MarketQuoteApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    MarketQuoteApi api(client);
    boost::optional<utility::string_t> symbol = utility::conversions::to_string_t("symbol_example");
    boost::optional<utility::string_t> instrumentKey = utility::conversions::to_string_t("instrumentKey_example");

    // Market quotes and instruments - LTP quotes.
    try {
        auto response = api.ltp(symbol, instrumentKey).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling MarketQuoteApi->ltp: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**symbol** | boost::optional&lt;utility::string_t&gt; | Comma separated list of symbols | [optional] pass `boost::none` to omit
**instrumentKey** | boost::optional&lt;utility::string_t&gt; | Comma separated list of instrument keys | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[GetMarketQuoteLastTradedPriceResponse](GetMarketQuoteLastTradedPriceResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)
