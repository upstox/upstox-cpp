# upstox_client::api::HistoryV3Api

All URIs are relative to *https://api.upstox.com*

Method | HTTP request | Description
------------- | ------------- | -------------
[**getHistoricalCandleDataRange**](HistoryV3Api.md#gethistoricalcandledatarange) | **GET** /v3/historical-candle/{instrumentKey}/{unit}/{interval}/{to_date}/{from_date} | Historical candle data
[**getHistoricalCandleData**](HistoryV3Api.md#gethistoricalcandledata) | **GET** /v3/historical-candle/{instrumentKey}/{unit}/{interval}/{to_date} | Historical candle data
[**getIntraDayCandleData**](HistoryV3Api.md#getintradaycandledata) | **GET** /v3/historical-candle/intraday/{instrumentKey}/{unit}/{interval} | Intra day candle data


## getHistoricalCandleDataRange

> std::shared_ptr&lt;GetHistoricalCandleResponse&gt; getHistoricalCandleDataRange(instrumentKey, unit, interval, toDate, fromDate)

Historical candle data

Get OHLC values for all instruments for the present trading day with expanded interval options

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/HistoryV3Api.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // This call needs no access token
    auto client = upstox::client("");
    HistoryV3Api api(client);
    utility::string_t instrumentKey = utility::conversions::to_string_t("instrumentKey_example");
    utility::string_t unit = utility::conversions::to_string_t("unit_example");
    int32_t interval = 56;
    utility::string_t toDate = utility::conversions::to_string_t("toDate_example");
    utility::string_t fromDate = utility::conversions::to_string_t("fromDate_example");

    // Historical candle data
    try {
        auto response = api.getHistoricalCandleDataRange(instrumentKey, unit, interval, toDate, fromDate).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling HistoryV3Api->getHistoricalCandleDataRange: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**instrumentKey** | utility::string_t |  | [required]
**unit** | utility::string_t |  | [required]
**interval** | int32_t |  | [required]
**toDate** | utility::string_t |  | [required]
**fromDate** | utility::string_t |  | [required]

### Return type

std::shared_ptr&lt;[GetHistoricalCandleResponse](GetHistoricalCandleResponse.md)&gt;

### Authorization

No authorization required

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getHistoricalCandleData

> std::shared_ptr&lt;GetHistoricalCandleResponse&gt; getHistoricalCandleData(instrumentKey, unit, interval, toDate)

Historical candle data

Get OHLC values for all instruments for the present trading day with expanded interval options.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/HistoryV3Api.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // This call needs no access token
    auto client = upstox::client("");
    HistoryV3Api api(client);
    utility::string_t instrumentKey = utility::conversions::to_string_t("instrumentKey_example");
    utility::string_t unit = utility::conversions::to_string_t("unit_example");
    int32_t interval = 56;
    utility::string_t toDate = utility::conversions::to_string_t("toDate_example");

    // Historical candle data
    try {
        auto response = api.getHistoricalCandleData(instrumentKey, unit, interval, toDate).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling HistoryV3Api->getHistoricalCandleData: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**instrumentKey** | utility::string_t |  | [required]
**unit** | utility::string_t |  | [required]
**interval** | int32_t |  | [required]
**toDate** | utility::string_t |  | [required]

### Return type

std::shared_ptr&lt;[GetHistoricalCandleResponse](GetHistoricalCandleResponse.md)&gt;

### Authorization

No authorization required

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getIntraDayCandleData

> std::shared_ptr&lt;GetIntraDayCandleResponse&gt; getIntraDayCandleData(instrumentKey, unit, interval)

Intra day candle data

Get OHLC values for all instruments for the present trading day

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/HistoryV3Api.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // This call needs no access token
    auto client = upstox::client("");
    HistoryV3Api api(client);
    utility::string_t instrumentKey = utility::conversions::to_string_t("instrumentKey_example");
    utility::string_t unit = utility::conversions::to_string_t("unit_example");
    int32_t interval = 56;

    // Intra day candle data
    try {
        auto response = api.getIntraDayCandleData(instrumentKey, unit, interval).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling HistoryV3Api->getIntraDayCandleData: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**instrumentKey** | utility::string_t |  | [required]
**unit** | utility::string_t |  | [required]
**interval** | int32_t |  | [required]

### Return type

std::shared_ptr&lt;[GetIntraDayCandleResponse](GetIntraDayCandleResponse.md)&gt;

### Authorization

No authorization required

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)
