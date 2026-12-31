# upstox_client::api::ExpiredInstrumentApi

All URIs are relative to *https://api.upstox.com*

Method | HTTP request | Description
------------- | ------------- | -------------
[**getExpiredFutureContracts**](ExpiredInstrumentApi.md#getexpiredfuturecontracts) | **GET** /v2/expired-instruments/future/contract | Expired instruments - Get future contracts
[**getExpiredHistoricalCandleData**](ExpiredInstrumentApi.md#getexpiredhistoricalcandledata) | **GET** /v2/expired-instruments/historical-candle/{expired_instrument_key}/{interval}/{to_date}/{from_date} | Expired Historical candle data
[**getExpiredOptionContracts**](ExpiredInstrumentApi.md#getexpiredoptioncontracts) | **GET** /v2/expired-instruments/option/contract | Get expired option contracts
[**getExpiries**](ExpiredInstrumentApi.md#getexpiries) | **GET** /v2/expired-instruments/expiries | Expired instruments - Get expiries


## getExpiredFutureContracts

> std::shared_ptr&lt;GetExpiredFuturesContractResponse&gt; getExpiredFutureContracts(instrumentKey, expiryDate)

Expired instruments - Get future contracts

This API provides the functionality to retrieve expired future contracts for a given instrument key and expiry date.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/ExpiredInstrumentApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    ExpiredInstrumentApi api(client);
    utility::string_t instrumentKey = utility::conversions::to_string_t("instrumentKey_example");
    utility::string_t expiryDate = utility::conversions::to_string_t("expiryDate_example");

    // Expired instruments - Get future contracts
    try {
        auto response = api.getExpiredFutureContracts(instrumentKey, expiryDate).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling ExpiredInstrumentApi->getExpiredFutureContracts: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**instrumentKey** | utility::string_t | Instrument Key of asset | [required]
**expiryDate** | utility::string_t | Expiry date of the instrument | [required]

### Return type

std::shared_ptr&lt;[GetExpiredFuturesContractResponse](GetExpiredFuturesContractResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getExpiredHistoricalCandleData

> std::shared_ptr&lt;GetHistoricalCandleResponse&gt; getExpiredHistoricalCandleData(expiredInstrumentKey, interval, toDate, fromDate)

Expired Historical candle data

Get Expired OHLC values for all instruments across various timeframes. Expired Historical data can be fetched for the following durations. 1minute: last 1 month candles till endDate 30minute: last 1 year candles till endDate day: last 1 year candles till endDate week: last 10 year candles till endDate month: last 10 year candles till endDate

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/ExpiredInstrumentApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    ExpiredInstrumentApi api(client);
    utility::string_t expiredInstrumentKey = utility::conversions::to_string_t("expiredInstrumentKey_example");
    utility::string_t interval = utility::conversions::to_string_t("interval_example");
    utility::string_t toDate = utility::conversions::to_string_t("toDate_example");
    utility::string_t fromDate = utility::conversions::to_string_t("fromDate_example");

    // Expired Historical candle data
    try {
        auto response = api.getExpiredHistoricalCandleData(expiredInstrumentKey, interval, toDate, fromDate).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling ExpiredInstrumentApi->getExpiredHistoricalCandleData: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**expiredInstrumentKey** | utility::string_t | Expired Instrument Key of asset | [required]
**interval** | utility::string_t | Interval to get expired ohlc data | [required]
**toDate** | utility::string_t | to date | [required]
**fromDate** | utility::string_t | from date | [required]

### Return type

std::shared_ptr&lt;[GetHistoricalCandleResponse](GetHistoricalCandleResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getExpiredOptionContracts

> std::shared_ptr&lt;GetOptionContractResponse&gt; getExpiredOptionContracts(instrumentKey, expiryDate)

Get expired option contracts

This API provides the functionality to retrieve the expired option contracts

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/ExpiredInstrumentApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    ExpiredInstrumentApi api(client);
    utility::string_t instrumentKey = utility::conversions::to_string_t("instrumentKey_example");
    utility::string_t expiryDate = utility::conversions::to_string_t("expiryDate_example");

    // Get expired option contracts
    try {
        auto response = api.getExpiredOptionContracts(instrumentKey, expiryDate).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling ExpiredInstrumentApi->getExpiredOptionContracts: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**instrumentKey** | utility::string_t | Instrument key for an underlying symbol | [required]
**expiryDate** | utility::string_t | Expiry date in format: YYYY-mm-dd | [required]

### Return type

std::shared_ptr&lt;[GetOptionContractResponse](GetOptionContractResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getExpiries

> std::shared_ptr&lt;GetExpiriesResponse&gt; getExpiries(instrumentKey)

Expired instruments - Get expiries

This API provides the functionality to retrieve expiry dates for a given instrument key.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/ExpiredInstrumentApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    ExpiredInstrumentApi api(client);
    utility::string_t instrumentKey = utility::conversions::to_string_t("instrumentKey_example");

    // Expired instruments - Get expiries
    try {
        auto response = api.getExpiries(instrumentKey).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling ExpiredInstrumentApi->getExpiries: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**instrumentKey** | utility::string_t | Instrument Key of asset | [required]

### Return type

std::shared_ptr&lt;[GetExpiriesResponse](GetExpiriesResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)
