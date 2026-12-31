# upstox_client::api::USMarketHolidaysAndTimingsApi

All URIs are relative to *https://api.upstox.com*

Method | HTTP request | Description
------------- | ------------- | -------------
[**getUsExchangeTimings**](USMarketHolidaysAndTimingsApi.md#getusexchangetimings) | **GET** /v2/us/market/timings/{date} | Get US market timings on a date
[**getUsHoliday**](USMarketHolidaysAndTimingsApi.md#getusholiday) | **GET** /v2/us/market/holidays/{date} | Get US market holiday on a date
[**getUsHolidays**](USMarketHolidaysAndTimingsApi.md#getusholidays) | **GET** /v2/us/market/holidays | Get US market holidays
[**getUsMarketStatus**](USMarketHolidaysAndTimingsApi.md#getusmarketstatus) | **GET** /v2/us/market/status | Get US market status


## getUsExchangeTimings

> std::shared_ptr&lt;GetUsExchangeTimingResponse&gt; getUsExchangeTimings(date)

Get US market timings on a date

Returns the US regular and overnight session times on the date, or an empty list when closed.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/USMarketHolidaysAndTimingsApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // This call needs no access token
    auto client = upstox::client("");
    USMarketHolidaysAndTimingsApi api(client);
    utility::string_t date = utility::conversions::to_string_t("date_example");

    // Get US market timings on a date
    try {
        auto response = api.getUsExchangeTimings(date).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling USMarketHolidaysAndTimingsApi->getUsExchangeTimings: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**date** | utility::string_t |  | [required]

### Return type

std::shared_ptr&lt;[GetUsExchangeTimingResponse](GetUsExchangeTimingResponse.md)&gt;

### Authorization

No authorization required

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getUsHoliday

> std::shared_ptr&lt;GetUsHolidayResponse&gt; getUsHoliday(date)

Get US market holiday on a date

Returns the US market holiday on the date, or an empty list.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/USMarketHolidaysAndTimingsApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // This call needs no access token
    auto client = upstox::client("");
    USMarketHolidaysAndTimingsApi api(client);
    utility::string_t date = utility::conversions::to_string_t("date_example");

    // Get US market holiday on a date
    try {
        auto response = api.getUsHoliday(date).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling USMarketHolidaysAndTimingsApi->getUsHoliday: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**date** | utility::string_t |  | [required]

### Return type

std::shared_ptr&lt;[GetUsHolidayResponse](GetUsHolidayResponse.md)&gt;

### Authorization

No authorization required

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getUsHolidays

> std::shared_ptr&lt;GetUsHolidayResponse&gt; getUsHolidays()

Get US market holidays

Returns the US market holidays of the current year.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/USMarketHolidaysAndTimingsApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // This call needs no access token
    auto client = upstox::client("");
    USMarketHolidaysAndTimingsApi api(client);

    // Get US market holidays
    try {
        auto response = api.getUsHolidays().get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling USMarketHolidaysAndTimingsApi->getUsHolidays: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

This endpoint does not need any parameter.

### Return type

std::shared_ptr&lt;[GetUsHolidayResponse](GetUsHolidayResponse.md)&gt;

### Authorization

No authorization required

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getUsMarketStatus

> std::shared_ptr&lt;GetMarketStatusResponse&gt; getUsMarketStatus()

Get US market status

Returns the live status of the US market.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/USMarketHolidaysAndTimingsApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    USMarketHolidaysAndTimingsApi api(client);

    // Get US market status
    try {
        auto response = api.getUsMarketStatus().get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling USMarketHolidaysAndTimingsApi->getUsMarketStatus: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

This endpoint does not need any parameter.

### Return type

std::shared_ptr&lt;[GetMarketStatusResponse](GetMarketStatusResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)
