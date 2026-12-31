# upstox_client::api::PostTradeApi

All URIs are relative to *https://api.upstox.com*

Method | HTTP request | Description
------------- | ------------- | -------------
[**getTradesByDateRange**](PostTradeApi.md#gettradesbydaterange) | **GET** /v2/charges/historical-trades | Get historical trades


## getTradesByDateRange

> std::shared_ptr&lt;TradeHistoryResponse&gt; getTradesByDateRange(startDate, endDate, pageNumber, pageSize, segment)

Get historical trades

This API retrieves the trade history for a specified time interval.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/PostTradeApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    PostTradeApi api(client);
    utility::string_t startDate = utility::conversions::to_string_t("startDate_example");
    utility::string_t endDate = utility::conversions::to_string_t("endDate_example");
    int32_t pageNumber = 56;
    int32_t pageSize = 56;
    boost::optional<utility::string_t> segment = utility::conversions::to_string_t("segment_example");

    // Get historical trades
    try {
        auto response = api.getTradesByDateRange(startDate, endDate, pageNumber, pageSize, segment).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling PostTradeApi->getTradesByDateRange: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**startDate** | utility::string_t | Date from which trade history needs to be fetched. Date in YYYY-mm-dd format | [required]
**endDate** | utility::string_t | Date till which history needs needs to be fetched. Date in YYYY-mm-dd format | [required]
**pageNumber** | int32_t | Page number for which you want to fetch trade history | [required]
**pageSize** | int32_t | How many records you want for a page | [required]
**segment** | boost::optional&lt;utility::string_t&gt; | Segment for which data is requested can be from the following options EQ - Equity,   FO - Futures and Options,   COM  - Commodity,   CD - Currency Derivatives MF - Mutual Funds | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[TradeHistoryResponse](TradeHistoryResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)
