# upstox_client::api::MarketQuoteV3Api

All URIs are relative to *https://api.upstox.com*

Method | HTTP request | Description
------------- | ------------- | -------------
[**getFullMarketQuoteV3**](MarketQuoteV3Api.md#getfullmarketquotev3) | **GET** /v3/market-quote/quotes | Market quotes and instruments - Full market quotes
[**getLtp**](MarketQuoteV3Api.md#getltp) | **GET** /v3/market-quote/ltp | Market quotes and instruments - LTP quotes.
[**getMarketQuoteOHLC**](MarketQuoteV3Api.md#getmarketquoteohlc) | **GET** /v3/market-quote/ohlc | Market quotes and instruments - OHLC quotes
[**getMarketQuoteOptionGreek**](MarketQuoteV3Api.md#getmarketquoteoptiongreek) | **GET** /v3/market-quote/option-greek | Market quotes and instruments - Option Greek


## getFullMarketQuoteV3

> std::shared_ptr&lt;GetFullMarketQuoteResponseV3&gt; getFullMarketQuoteV3(instrumentKey)

Market quotes and instruments - Full market quotes

This API provides the functionality to retrieve the full market quotes for one or more instruments.This API returns the complete market data snapshot of up to 500 instruments in one go, widened to carry every field published on the upstream extended feed.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/MarketQuoteV3Api.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    MarketQuoteV3Api api(client);
    boost::optional<utility::string_t> instrumentKey = utility::conversions::to_string_t("instrumentKey_example");

    // Market quotes and instruments - Full market quotes
    try {
        auto response = api.getFullMarketQuoteV3(instrumentKey).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling MarketQuoteV3Api->getFullMarketQuoteV3: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**instrumentKey** | boost::optional&lt;utility::string_t&gt; | Comma separated list of instrument keys | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[GetFullMarketQuoteResponseV3](GetFullMarketQuoteResponseV3.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getLtp

> std::shared_ptr&lt;GetMarketQuoteLastTradedPriceResponseV3&gt; getLtp(instrumentKey)

Market quotes and instruments - LTP quotes.

This API provides the functionality to retrieve the LTP quotes for one or more instruments.This API returns the LTPs of up to 500 instruments in one go.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/MarketQuoteV3Api.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    MarketQuoteV3Api api(client);
    boost::optional<utility::string_t> instrumentKey = utility::conversions::to_string_t("instrumentKey_example");

    // Market quotes and instruments - LTP quotes.
    try {
        auto response = api.getLtp(instrumentKey).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling MarketQuoteV3Api->getLtp: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**instrumentKey** | boost::optional&lt;utility::string_t&gt; | Comma separated list of instrument keys | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[GetMarketQuoteLastTradedPriceResponseV3](GetMarketQuoteLastTradedPriceResponseV3.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getMarketQuoteOHLC

> std::shared_ptr&lt;GetMarketQuoteOHLCResponseV3&gt; getMarketQuoteOHLC(interval, instrumentKey)

Market quotes and instruments - OHLC quotes

This API provides the functionality to retrieve the OHLC quotes for one or more instruments.This API returns the OHLC snapshots of up to 500 instruments in one go.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/MarketQuoteV3Api.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    MarketQuoteV3Api api(client);
    utility::string_t interval = utility::conversions::to_string_t("interval_example");
    boost::optional<utility::string_t> instrumentKey = utility::conversions::to_string_t("instrumentKey_example");

    // Market quotes and instruments - OHLC quotes
    try {
        auto response = api.getMarketQuoteOHLC(interval, instrumentKey).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling MarketQuoteV3Api->getMarketQuoteOHLC: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**interval** | utility::string_t | Interval to get ohlc data | [required]
**instrumentKey** | boost::optional&lt;utility::string_t&gt; | Comma separated list of instrument keys | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[GetMarketQuoteOHLCResponseV3](GetMarketQuoteOHLCResponseV3.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getMarketQuoteOptionGreek

> std::shared_ptr&lt;GetMarketQuoteOptionGreekResponseV3&gt; getMarketQuoteOptionGreek(instrumentKey)

Market quotes and instruments - Option Greek

This API provides the functionality to retrieve the Option Greek data for one or more instruments.This API returns the Option Greek data of up to 500 instruments in one go.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/MarketQuoteV3Api.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    MarketQuoteV3Api api(client);
    boost::optional<utility::string_t> instrumentKey = utility::conversions::to_string_t("instrumentKey_example");

    // Market quotes and instruments - Option Greek
    try {
        auto response = api.getMarketQuoteOptionGreek(instrumentKey).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling MarketQuoteV3Api->getMarketQuoteOptionGreek: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**instrumentKey** | boost::optional&lt;utility::string_t&gt; | Comma separated list of instrument keys | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[GetMarketQuoteOptionGreekResponseV3](GetMarketQuoteOptionGreekResponseV3.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)
