# upstox_client::api::MarketApi

All URIs are relative to *https://api.upstox.com*

Method | HTTP request | Description
------------- | ------------- | -------------
[**getChangeOiData**](MarketApi.md#getchangeoidata) | **GET** /v2/market/change-oi | Get Change in OI Data
[**getDiiData**](MarketApi.md#getdiidata) | **GET** /v2/market/dii | Get DII Data
[**getFiiData**](MarketApi.md#getfiidata) | **GET** /v2/market/fii | Get FII Data
[**getMaxPainData**](MarketApi.md#getmaxpaindata) | **GET** /v2/market/max-pain | Get Max Pain Data
[**getOiData**](MarketApi.md#getoidata) | **GET** /v2/market/oi | Get OI Data
[**getPcrData**](MarketApi.md#getpcrdata) | **GET** /v2/market/pcr | Get PCR Data
[**getSmartlistFutures**](MarketApi.md#getsmartlistfutures) | **GET** /v2/market/smartlist/futures | Get Smartlist Futures
[**getSmartlistMtf**](MarketApi.md#getsmartlistmtf) | **GET** /v2/market/smartlist/mtf | Get Smartlist MTF
[**getSmartlistOptions**](MarketApi.md#getsmartlistoptions) | **GET** /v2/market/smartlist/options | Get Smartlist Options


## getChangeOiData

> std::shared_ptr&lt;AnalyticsResponse&gt; getChangeOiData(instrumentKey, expiry, date, interval)

Get Change in OI Data

Fetches change in OI data for the given instrument key, expiry, date and interval.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/MarketApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    MarketApi api(client);
    utility::string_t instrumentKey = utility::conversions::to_string_t("instrumentKey_example");
    utility::string_t expiry = utility::conversions::to_string_t("expiry_example");
    utility::string_t date = utility::conversions::to_string_t("date_example");
    int32_t interval = 56;

    // Get Change in OI Data
    try {
        auto response = api.getChangeOiData(instrumentKey, expiry, date, interval).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling MarketApi->getChangeOiData: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**instrumentKey** | utility::string_t | Underlying asset instrument key | [required]
**expiry** | utility::string_t | Expiry date in YYYY-MM-DD format | [required]
**date** | utility::string_t | Date in YYYY-MM-DD format for which change OI data is required | [required]
**interval** | int32_t | Number of days for which difference in OI is required | [required]

### Return type

std::shared_ptr&lt;[AnalyticsResponse](AnalyticsResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getDiiData

> std::shared_ptr&lt;AnalyticsResponse&gt; getDiiData(dataType, interval, from)

Get DII Data

Fetches DII activity data for the given interval.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/MarketApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    MarketApi api(client);
    utility::string_t dataType = utility::conversions::to_string_t("dataType_example");
    utility::string_t interval = utility::conversions::to_string_t("interval_example");
    boost::optional<utility::string_t> from = utility::conversions::to_string_t("from_example");

    // Get DII Data
    try {
        auto response = api.getDiiData(dataType, interval, from).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling MarketApi->getDiiData: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**dataType** | utility::string_t | Data type. Allowed value: NSE_EQ|CASH | [required]
**interval** | utility::string_t | Interval. Allowed values: 1D, 1M | [required]
**from** | boost::optional&lt;utility::string_t&gt; | Start date in YYYY-MM-DD format | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[AnalyticsResponse](AnalyticsResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getFiiData

> std::shared_ptr&lt;AnalyticsResponse&gt; getFiiData(dataType, interval, from)

Get FII Data

Fetches FII activity data for the given data type and interval.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/MarketApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    MarketApi api(client);
    utility::string_t dataType = utility::conversions::to_string_t("dataType_example");
    utility::string_t interval = utility::conversions::to_string_t("interval_example");
    boost::optional<utility::string_t> from = utility::conversions::to_string_t("from_example");

    // Get FII Data
    try {
        auto response = api.getFiiData(dataType, interval, from).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling MarketApi->getFiiData: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**dataType** | utility::string_t | Data type. Allowed values: NSE_FO|INDEX_FUTURES, NSE_FO|STOCK_FUTURES, NSE_FO|INDEX_OPTIONS, NSE_FO|STOCK_OPTIONS, NSE_EQ|CASH | [required]
**interval** | utility::string_t | Interval. Allowed values: 1D, 1M | [required]
**from** | boost::optional&lt;utility::string_t&gt; | Start date in YYYY-MM-DD format | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[AnalyticsResponse](AnalyticsResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getMaxPainData

> std::shared_ptr&lt;AnalyticsResponse&gt; getMaxPainData(instrumentKey, expiry, date, bucketInterval)

Get Max Pain Data

Fetches Max Pain data for the given instrument key, expiry, date and bucket interval.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/MarketApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    MarketApi api(client);
    utility::string_t instrumentKey = utility::conversions::to_string_t("instrumentKey_example");
    utility::string_t expiry = utility::conversions::to_string_t("expiry_example");
    utility::string_t date = utility::conversions::to_string_t("date_example");
    int32_t bucketInterval = 56;

    // Get Max Pain Data
    try {
        auto response = api.getMaxPainData(instrumentKey, expiry, date, bucketInterval).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling MarketApi->getMaxPainData: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**instrumentKey** | utility::string_t | Underlying asset instrument key | [required]
**expiry** | utility::string_t | Expiry date in YYYY-MM-DD format | [required]
**date** | utility::string_t | Date in YYYY-MM-DD format for which Max Pain data is required | [required]
**bucketInterval** | int32_t | Bucket interval in minutes for the insights list | [required]

### Return type

std::shared_ptr&lt;[AnalyticsResponse](AnalyticsResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getOiData

> std::shared_ptr&lt;AnalyticsResponse&gt; getOiData(instrumentKey, expiry, date)

Get OI Data

Fetches OI data for the given instrument key, expiry and date.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/MarketApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    MarketApi api(client);
    utility::string_t instrumentKey = utility::conversions::to_string_t("instrumentKey_example");
    utility::string_t expiry = utility::conversions::to_string_t("expiry_example");
    utility::string_t date = utility::conversions::to_string_t("date_example");

    // Get OI Data
    try {
        auto response = api.getOiData(instrumentKey, expiry, date).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling MarketApi->getOiData: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**instrumentKey** | utility::string_t | Underlying asset instrument key | [required]
**expiry** | utility::string_t | Expiry date in YYYY-MM-DD format | [required]
**date** | utility::string_t | Date in YYYY-MM-DD format for which OI data is required | [required]

### Return type

std::shared_ptr&lt;[AnalyticsResponse](AnalyticsResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getPcrData

> std::shared_ptr&lt;AnalyticsResponse&gt; getPcrData(instrumentKey, expiry, date, bucketInterval)

Get PCR Data

Fetches PCR (Put-Call Ratio) data for the given instrument key, expiry, date and bucket interval.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/MarketApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    MarketApi api(client);
    utility::string_t instrumentKey = utility::conversions::to_string_t("instrumentKey_example");
    utility::string_t expiry = utility::conversions::to_string_t("expiry_example");
    utility::string_t date = utility::conversions::to_string_t("date_example");
    int32_t bucketInterval = 56;

    // Get PCR Data
    try {
        auto response = api.getPcrData(instrumentKey, expiry, date, bucketInterval).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling MarketApi->getPcrData: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**instrumentKey** | utility::string_t | Underlying asset instrument key | [required]
**expiry** | utility::string_t | Expiry date in YYYY-MM-DD format | [required]
**date** | utility::string_t | Date in YYYY-MM-DD format for which PCR data is required | [required]
**bucketInterval** | int32_t | Bucket interval in minutes for the insights list | [required]

### Return type

std::shared_ptr&lt;[AnalyticsResponse](AnalyticsResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getSmartlistFutures

> std::shared_ptr&lt;AnalyticsResponse&gt; getSmartlistFutures(assetType, category, pageNumber, pageSize)

Get Smartlist Futures

Fetches the smartlist of futures for the given asset type and category.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/MarketApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    MarketApi api(client);
    boost::optional<utility::string_t> assetType = utility::conversions::to_string_t("assetType_example");
    boost::optional<utility::string_t> category = utility::conversions::to_string_t("category_example");
    boost::optional<int32_t> pageNumber = 56;
    boost::optional<int32_t> pageSize = 56;

    // Get Smartlist Futures
    try {
        auto response = api.getSmartlistFutures(assetType, category, pageNumber, pageSize).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling MarketApi->getSmartlistFutures: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**assetType** | boost::optional&lt;utility::string_t&gt; | Asset type. Allowed values: INDEX, STOCK, COMMODITY | [optional] pass `boost::none` to omit
**category** | boost::optional&lt;utility::string_t&gt; | Category. Allowed values: TOP_TRADED, MOST_ACTIVE, OI_GAINERS, OI_LOSERS, PRICE_GAINERS, PRICE_LOSERS, PREMIUM, DISCOUNT (COMMODITY supports only: TOP_TRADED, MOST_ACTIVE, OI_GAINERS, OI_LOSERS) | [optional] pass `boost::none` to omit
**pageNumber** | boost::optional&lt;int32_t&gt; | Page number (optional, 1-indexed) | [optional] pass `boost::none` to omit
**pageSize** | boost::optional&lt;int32_t&gt; | Page size (optional, max 50) | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[AnalyticsResponse](AnalyticsResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getSmartlistMtf

> std::shared_ptr&lt;AnalyticsResponse&gt; getSmartlistMtf(pageNumber, pageSize)

Get Smartlist MTF

Fetches the smartlist of MTF (Margin Trade Funding) stocks. Prices are enriched with live LTP data.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/MarketApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    MarketApi api(client);
    boost::optional<int32_t> pageNumber = 56;
    boost::optional<int32_t> pageSize = 56;

    // Get Smartlist MTF
    try {
        auto response = api.getSmartlistMtf(pageNumber, pageSize).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling MarketApi->getSmartlistMtf: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**pageNumber** | boost::optional&lt;int32_t&gt; | Page number (optional, 1-indexed) | [optional] pass `boost::none` to omit
**pageSize** | boost::optional&lt;int32_t&gt; | Page size (optional, max 50) | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[AnalyticsResponse](AnalyticsResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getSmartlistOptions

> std::shared_ptr&lt;AnalyticsResponse&gt; getSmartlistOptions(assetType, category, pageNumber, pageSize)

Get Smartlist Options

Fetches the smartlist of options for the given asset type and category.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/MarketApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    MarketApi api(client);
    boost::optional<utility::string_t> assetType = utility::conversions::to_string_t("assetType_example");
    boost::optional<utility::string_t> category = utility::conversions::to_string_t("category_example");
    boost::optional<int32_t> pageNumber = 56;
    boost::optional<int32_t> pageSize = 56;

    // Get Smartlist Options
    try {
        auto response = api.getSmartlistOptions(assetType, category, pageNumber, pageSize).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling MarketApi->getSmartlistOptions: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**assetType** | boost::optional&lt;utility::string_t&gt; | Asset type. Allowed values: INDEX, STOCK, COMMODITY | [optional] pass `boost::none` to omit
**category** | boost::optional&lt;utility::string_t&gt; | Category. Allowed values: TOP_TRADED, MOST_ACTIVE, OI_GAINERS, OI_LOSERS, PRICE_GAINERS, PRICE_LOSERS, IV_GAINERS, IV_LOSERS, UNDER_5000, UNDER_10000 (COMMODITY supports only: TOP_TRADED, MOST_ACTIVE, OI_GAINERS, OI_LOSERS) | [optional] pass `boost::none` to omit
**pageNumber** | boost::optional&lt;int32_t&gt; | Page number (optional, 1-indexed) | [optional] pass `boost::none` to omit
**pageSize** | boost::optional&lt;int32_t&gt; | Page size (optional, max 50) | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[AnalyticsResponse](AnalyticsResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)
