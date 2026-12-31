# upstox_client::api::MarketHolidaysAndTimingsApi

All URIs are relative to *https://api.upstox.com*

Method | HTTP request | Description
------------- | ------------- | -------------
[**getExchangeTimings**](MarketHolidaysAndTimingsApi.md#getexchangetimings) | **GET** /v2/market/timings/{date} | Get Exchange Timings on particular date
[**getHoliday**](MarketHolidaysAndTimingsApi.md#getholiday) | **GET** /v2/market/holidays/{date} | Get Holiday on particular date
[**getHolidays**](MarketHolidaysAndTimingsApi.md#getholidays) | **GET** /v2/market/holidays | Get Holiday list of current year
[**getMarketStatus**](MarketHolidaysAndTimingsApi.md#getmarketstatus) | **GET** /v2/market/status/{exchange} | Get Market status for particular exchange


## getExchangeTimings

> std::shared_ptr&lt;GetExchangeTimingResponse&gt; getExchangeTimings(date)

Get Exchange Timings on particular date

This API provides the functionality to retrieve the exchange timings on particular date

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/MarketHolidaysAndTimingsApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // This call needs no access token
    auto client = upstox::client("");
    MarketHolidaysAndTimingsApi api(client);
    utility::string_t date = utility::conversions::to_string_t("date_example");

    // Get Exchange Timings on particular date
    try {
        auto response = api.getExchangeTimings(date).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling MarketHolidaysAndTimingsApi->getExchangeTimings: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**date** | utility::string_t |  | [required]

### Return type

std::shared_ptr&lt;[GetExchangeTimingResponse](GetExchangeTimingResponse.md)&gt;

### Authorization

No authorization required

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getHoliday

> std::shared_ptr&lt;GetHolidayResponse&gt; getHoliday(date)

Get Holiday on particular date

This API provides the functionality to retrieve the holiday on particular date

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/MarketHolidaysAndTimingsApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // This call needs no access token
    auto client = upstox::client("");
    MarketHolidaysAndTimingsApi api(client);
    utility::string_t date = utility::conversions::to_string_t("date_example");

    // Get Holiday on particular date
    try {
        auto response = api.getHoliday(date).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling MarketHolidaysAndTimingsApi->getHoliday: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**date** | utility::string_t |  | [required]

### Return type

std::shared_ptr&lt;[GetHolidayResponse](GetHolidayResponse.md)&gt;

### Authorization

No authorization required

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getHolidays

> std::shared_ptr&lt;GetHolidayResponse&gt; getHolidays()

Get Holiday list of current year

This API provides the functionality to retrieve the holiday list of current year

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/MarketHolidaysAndTimingsApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // This call needs no access token
    auto client = upstox::client("");
    MarketHolidaysAndTimingsApi api(client);

    // Get Holiday list of current year
    try {
        auto response = api.getHolidays().get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling MarketHolidaysAndTimingsApi->getHolidays: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

This endpoint does not need any parameter.

### Return type

std::shared_ptr&lt;[GetHolidayResponse](GetHolidayResponse.md)&gt;

### Authorization

No authorization required

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getMarketStatus

> std::shared_ptr&lt;GetMarketStatusResponse&gt; getMarketStatus(exchange)

Get Market status for particular exchange

This API provides the functionality to retrieve the market status for particular exchange

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/MarketHolidaysAndTimingsApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    MarketHolidaysAndTimingsApi api(client);
    utility::string_t exchange = utility::conversions::to_string_t("exchange_example");

    // Get Market status for particular exchange
    try {
        auto response = api.getMarketStatus(exchange).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling MarketHolidaysAndTimingsApi->getMarketStatus: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**exchange** | utility::string_t |  | [required]

### Return type

std::shared_ptr&lt;[GetMarketStatusResponse](GetMarketStatusResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)
