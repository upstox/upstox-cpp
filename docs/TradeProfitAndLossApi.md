# upstox_client::api::TradeProfitAndLossApi

All URIs are relative to *https://api.upstox.com*

Method | HTTP request | Description
------------- | ------------- | -------------
[**getProfitAndLossCharges**](TradeProfitAndLossApi.md#getprofitandlosscharges) | **GET** /v2/trade/profit-loss/charges | Get profit and loss on trades
[**getTradeWiseProfitAndLossData**](TradeProfitAndLossApi.md#gettradewiseprofitandlossdata) | **GET** /v2/trade/profit-loss/data | Get Trade-wise Profit and Loss Report Data
[**getTradeWiseProfitAndLossMetaData**](TradeProfitAndLossApi.md#gettradewiseprofitandlossmetadata) | **GET** /v2/trade/profit-loss/metadata | Get profit and loss meta data on trades


## getProfitAndLossCharges

> std::shared_ptr&lt;GetProfitAndLossChargesResponse&gt; getProfitAndLossCharges(segment, financialYear, fromDate, toDate)

Get profit and loss on trades

This API gives the charges incurred by users for their trades

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/TradeProfitAndLossApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    TradeProfitAndLossApi api(client);
    utility::string_t segment = utility::conversions::to_string_t("segment_example");
    utility::string_t financialYear = utility::conversions::to_string_t("financialYear_example");
    boost::optional<utility::string_t> fromDate = utility::conversions::to_string_t("fromDate_example");
    boost::optional<utility::string_t> toDate = utility::conversions::to_string_t("toDate_example");

    // Get profit and loss on trades
    try {
        auto response = api.getProfitAndLossCharges(segment, financialYear, fromDate, toDate).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling TradeProfitAndLossApi->getProfitAndLossCharges: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**segment** | utility::string_t | Segment for which data is requested can be from the following options EQ - Equity,   FO - Futures and Options,   COM  - Commodity,   CD - Currency Derivatives | [required]
**financialYear** | utility::string_t | Financial year for which data has been requested. Concatenation of last 2 digits of from year and to year Sample:for 2021-2022, financial_year will be 2122 | [required]
**fromDate** | boost::optional&lt;utility::string_t&gt; | Date from which data needs to be fetched. from_date and to_date should fall under the same financial year as mentioned in financial_year attribute. Date in dd-mm-yyyy format | [optional] pass `boost::none` to omit
**toDate** | boost::optional&lt;utility::string_t&gt; | Date till which data needs to be fetched. from_date and to_date should fall under the same financial year as mentioned in financial_year attribute. Date in dd-mm-yyyy format | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[GetProfitAndLossChargesResponse](GetProfitAndLossChargesResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getTradeWiseProfitAndLossData

> std::shared_ptr&lt;GetTradeWiseProfitAndLossDataResponse&gt; getTradeWiseProfitAndLossData(segment, financialYear, pageNumber, pageSize, fromDate, toDate)

Get Trade-wise Profit and Loss Report Data

This API gives the data of the realised Profit and Loss report requested by a user

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/TradeProfitAndLossApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    TradeProfitAndLossApi api(client);
    utility::string_t segment = utility::conversions::to_string_t("segment_example");
    utility::string_t financialYear = utility::conversions::to_string_t("financialYear_example");
    int32_t pageNumber = 56;
    int32_t pageSize = 56;
    boost::optional<utility::string_t> fromDate = utility::conversions::to_string_t("fromDate_example");
    boost::optional<utility::string_t> toDate = utility::conversions::to_string_t("toDate_example");

    // Get Trade-wise Profit and Loss Report Data
    try {
        auto response = api.getTradeWiseProfitAndLossData(segment, financialYear, pageNumber, pageSize, fromDate, toDate).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling TradeProfitAndLossApi->getTradeWiseProfitAndLossData: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**segment** | utility::string_t | Segment for which data is requested can be from the following options EQ - Equity,   FO - Futures and Options,   COM  - Commodity,   CD - Currency Derivatives | [required]
**financialYear** | utility::string_t | Financial year for which data has been requested. Concatenation of last 2 digits of from year and to year Sample:for 2021-2022, financial_year will be 2122 | [required]
**pageNumber** | int32_t | Page Number, the pages are starting from 1 | [required]
**pageSize** | int32_t | Page size for pagination. The maximum page size value is obtained from P and L report metadata API. | [required]
**fromDate** | boost::optional&lt;utility::string_t&gt; | Date from which data needs to be fetched. from_date and to_date should fall under the same financial year as mentioned in financial_year attribute. Date in dd-mm-yyyy format | [optional] pass `boost::none` to omit
**toDate** | boost::optional&lt;utility::string_t&gt; | Date till which data needs to be fetched. from_date and to_date should fall under the same financial year as mentioned in financial_year attribute. Date in dd-mm-yyyy format | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[GetTradeWiseProfitAndLossDataResponse](GetTradeWiseProfitAndLossDataResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getTradeWiseProfitAndLossMetaData

> std::shared_ptr&lt;GetTradeWiseProfitAndLossMetaDataResponse&gt; getTradeWiseProfitAndLossMetaData(segment, financialYear, fromDate, toDate)

Get profit and loss meta data on trades

This API gives the data of the realised Profit and Loss report requested by a user

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/TradeProfitAndLossApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    TradeProfitAndLossApi api(client);
    utility::string_t segment = utility::conversions::to_string_t("segment_example");
    utility::string_t financialYear = utility::conversions::to_string_t("financialYear_example");
    boost::optional<utility::string_t> fromDate = utility::conversions::to_string_t("fromDate_example");
    boost::optional<utility::string_t> toDate = utility::conversions::to_string_t("toDate_example");

    // Get profit and loss meta data on trades
    try {
        auto response = api.getTradeWiseProfitAndLossMetaData(segment, financialYear, fromDate, toDate).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling TradeProfitAndLossApi->getTradeWiseProfitAndLossMetaData: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**segment** | utility::string_t | Segment for which data is requested can be from the following options EQ - Equity,   FO - Futures and Options,   COM  - Commodity,   CD - Currency Derivatives | [required]
**financialYear** | utility::string_t | Financial year for which data has been requested. Concatenation of last 2 digits of from year and to year Sample:for 2021-2022, financial_year will be 2122 | [required]
**fromDate** | boost::optional&lt;utility::string_t&gt; | Date from which data needs to be fetched. from_date and to_date should fall under the same financial year as mentioned in financial_year attribute. Date in dd-mm-yyyy format | [optional] pass `boost::none` to omit
**toDate** | boost::optional&lt;utility::string_t&gt; | Date till which data needs to be fetched. from_date and to_date should fall under the same financial year as mentioned in financial_year attribute. Date in dd-mm-yyyy format | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[GetTradeWiseProfitAndLossMetaDataResponse](GetTradeWiseProfitAndLossMetaDataResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)
