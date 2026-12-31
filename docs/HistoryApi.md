# upstox_client::api::HistoryApi

All URIs are relative to *https://api.upstox.com*

Method | HTTP request | Description
------------- | ------------- | -------------
[**getHistoricalCandleData**](HistoryApi.md#gethistoricalcandledata) | **GET** /v2/historical-candle/{instrumentKey}/{interval}/{to_date} | Historical candle data
[**getHistoricalCandleDataRange**](HistoryApi.md#gethistoricalcandledatarange) | **GET** /v2/historical-candle/{instrumentKey}/{interval}/{to_date}/{from_date} | Historical candle data
[**getIntraDayCandleData**](HistoryApi.md#getintradaycandledata) | **GET** /v2/historical-candle/intraday/{instrumentKey}/{interval} | Intra day candle data


## getHistoricalCandleData

> std::shared_ptr&lt;GetHistoricalCandleResponse&gt; getHistoricalCandleData(instrumentKey, interval, toDate)

Historical candle data

Get OHLC values for all instruments across various timeframes. Historical data can be fetched for the following durations. 1minute: last 1 month candles till endDate 30minute: last 1 year candles till endDate day: last 1 year candles till endDate week: last 10 year candles till endDate month: last 10 year candles till endDate

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/HistoryApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // This call needs no access token
    auto client = upstox::client("");
    HistoryApi api(client);
    utility::string_t instrumentKey = utility::conversions::to_string_t("instrumentKey_example");
    utility::string_t interval = utility::conversions::to_string_t("interval_example");
    utility::string_t toDate = utility::conversions::to_string_t("toDate_example");

    // Historical candle data
    try {
        auto response = api.getHistoricalCandleData(instrumentKey, interval, toDate).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling HistoryApi->getHistoricalCandleData: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**instrumentKey** | utility::string_t |  | [required]
**interval** | utility::string_t |  | [required]
**toDate** | utility::string_t |  | [required]

### Return type

std::shared_ptr&lt;[GetHistoricalCandleResponse](GetHistoricalCandleResponse.md)&gt;

### Authorization

No authorization required

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getHistoricalCandleDataRange

> std::shared_ptr&lt;GetHistoricalCandleResponse&gt; getHistoricalCandleDataRange(instrumentKey, interval, toDate, fromDate)

Historical candle data

Get OHLC values for all instruments across various timeframes. Historical data can be fetched for the following durations. 1minute: last 1 month candles till endDate 30minute: last 1 year candles till endDate day: last 1 year candles till endDate week: last 10 year candles till endDate month: last 10 year candles till endDate

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/HistoryApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // This call needs no access token
    auto client = upstox::client("");
    HistoryApi api(client);
    utility::string_t instrumentKey = utility::conversions::to_string_t("instrumentKey_example");
    utility::string_t interval = utility::conversions::to_string_t("interval_example");
    utility::string_t toDate = utility::conversions::to_string_t("toDate_example");
    utility::string_t fromDate = utility::conversions::to_string_t("fromDate_example");

    // Historical candle data
    try {
        auto response = api.getHistoricalCandleDataRange(instrumentKey, interval, toDate, fromDate).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling HistoryApi->getHistoricalCandleDataRange: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**instrumentKey** | utility::string_t |  | [required]
**interval** | utility::string_t |  | [required]
**toDate** | utility::string_t |  | [required]
**fromDate** | utility::string_t |  | [required]

### Return type

std::shared_ptr&lt;[GetHistoricalCandleResponse](GetHistoricalCandleResponse.md)&gt;

### Authorization

No authorization required

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getIntraDayCandleData

> std::shared_ptr&lt;GetIntraDayCandleResponse&gt; getIntraDayCandleData(instrumentKey, interval)

Intra day candle data

Get OHLC values for all instruments for the present trading day

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/HistoryApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // This call needs no access token
    auto client = upstox::client("");
    HistoryApi api(client);
    utility::string_t instrumentKey = utility::conversions::to_string_t("instrumentKey_example");
    utility::string_t interval = utility::conversions::to_string_t("interval_example");

    // Intra day candle data
    try {
        auto response = api.getIntraDayCandleData(instrumentKey, interval).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling HistoryApi->getIntraDayCandleData: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**instrumentKey** | utility::string_t |  | [required]
**interval** | utility::string_t |  | [required]

### Return type

std::shared_ptr&lt;[GetIntraDayCandleResponse](GetIntraDayCandleResponse.md)&gt;

### Authorization

No authorization required

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)
