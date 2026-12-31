# upstox_client::api::FundamentalsApi

All URIs are relative to *https://api.upstox.com*

Method | HTTP request | Description
------------- | ------------- | -------------
[**getBalanceSheet**](FundamentalsApi.md#getbalancesheet) | **GET** /v2/fundamentals/{isin}/balance-sheet | Get Balance Sheet
[**getCashFlow**](FundamentalsApi.md#getcashflow) | **GET** /v2/fundamentals/{isin}/cash-flow | Get Cash Flow
[**getCompanyProfile**](FundamentalsApi.md#getcompanyprofile) | **GET** /v2/fundamentals/{isin}/profile | Get Company Profile
[**getCompetitors**](FundamentalsApi.md#getcompetitors) | **GET** /v2/fundamentals/{instrument_key}/competitors | Get Competitors
[**getCorporateActions**](FundamentalsApi.md#getcorporateactions) | **GET** /v2/fundamentals/{isin}/corporate-actions | Get Corporate Actions
[**getIncomeStatement**](FundamentalsApi.md#getincomestatement) | **GET** /v2/fundamentals/{isin}/income-statement | Get Income Statement
[**getKeyRatios**](FundamentalsApi.md#getkeyratios) | **GET** /v2/fundamentals/{isin}/key-ratios | Get Key Ratios
[**getShareHoldings**](FundamentalsApi.md#getshareholdings) | **GET** /v2/fundamentals/{isin}/share-holdings | Get Share Holdings


## getBalanceSheet

> std::shared_ptr&lt;BalanceSheetResponse&gt; getBalanceSheet(isin, type, fs)

Get Balance Sheet

Fetches balance sheet data for the given ISIN.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/FundamentalsApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    FundamentalsApi api(client);
    utility::string_t isin = utility::conversions::to_string_t("isin_example");
    boost::optional<utility::string_t> type = utility::conversions::to_string_t("type_example");
    boost::optional<bool> fs = true;

    // Get Balance Sheet
    try {
        auto response = api.getBalanceSheet(isin, type, fs).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling FundamentalsApi->getBalanceSheet: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**isin** | utility::string_t | ISIN of the company | [required]
**type** | boost::optional&lt;utility::string_t&gt; | Report type. Allowed values: consolidated or standalone | [optional] pass `boost::none` to omit
**fs** | boost::optional&lt;bool&gt; | Whether to include the full financial statement | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[BalanceSheetResponse](BalanceSheetResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getCashFlow

> std::shared_ptr&lt;CashFlowResponse&gt; getCashFlow(isin, type, fs)

Get Cash Flow

Fetches cash flow data for the given ISIN.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/FundamentalsApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    FundamentalsApi api(client);
    utility::string_t isin = utility::conversions::to_string_t("isin_example");
    boost::optional<utility::string_t> type = utility::conversions::to_string_t("type_example");
    boost::optional<bool> fs = true;

    // Get Cash Flow
    try {
        auto response = api.getCashFlow(isin, type, fs).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling FundamentalsApi->getCashFlow: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**isin** | utility::string_t | ISIN of the company | [required]
**type** | boost::optional&lt;utility::string_t&gt; | Report type. Allowed values: consolidated, standalone | [optional] pass `boost::none` to omit
**fs** | boost::optional&lt;bool&gt; | Whether to include the full financial statement | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[CashFlowResponse](CashFlowResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getCompanyProfile

> std::shared_ptr&lt;CompanyProfileResponse&gt; getCompanyProfile(isin)

Get Company Profile

Fetches company profile information for the given ISIN.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/FundamentalsApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    FundamentalsApi api(client);
    utility::string_t isin = utility::conversions::to_string_t("isin_example");

    // Get Company Profile
    try {
        auto response = api.getCompanyProfile(isin).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling FundamentalsApi->getCompanyProfile: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**isin** | utility::string_t | ISIN of the company | [required]

### Return type

std::shared_ptr&lt;[CompanyProfileResponse](CompanyProfileResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getCompetitors

> std::shared_ptr&lt;CompetitorsResponse&gt; getCompetitors(instrumentKey)

Get Competitors

Fetches the list of competitors for the given instrument_key.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/FundamentalsApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    FundamentalsApi api(client);
    utility::string_t instrumentKey = utility::conversions::to_string_t("instrumentKey_example");

    // Get Competitors
    try {
        auto response = api.getCompetitors(instrumentKey).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling FundamentalsApi->getCompetitors: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**instrumentKey** | utility::string_t | Instrument key of the company | [required]

### Return type

std::shared_ptr&lt;[CompetitorsResponse](CompetitorsResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getCorporateActions

> std::shared_ptr&lt;CorporateActionsResponse&gt; getCorporateActions(isin)

Get Corporate Actions

Fetches corporate actions for the given ISIN.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/FundamentalsApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    FundamentalsApi api(client);
    utility::string_t isin = utility::conversions::to_string_t("isin_example");

    // Get Corporate Actions
    try {
        auto response = api.getCorporateActions(isin).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling FundamentalsApi->getCorporateActions: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**isin** | utility::string_t | ISIN of the company | [required]

### Return type

std::shared_ptr&lt;[CorporateActionsResponse](CorporateActionsResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getIncomeStatement

> std::shared_ptr&lt;IncomeStatementResponse&gt; getIncomeStatement(isin, type, timePeriod, fs)

Get Income Statement

Fetches income statement data for the given ISIN.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/FundamentalsApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    FundamentalsApi api(client);
    utility::string_t isin = utility::conversions::to_string_t("isin_example");
    boost::optional<utility::string_t> type = utility::conversions::to_string_t("type_example");
    boost::optional<utility::string_t> timePeriod = utility::conversions::to_string_t("timePeriod_example");
    boost::optional<bool> fs = true;

    // Get Income Statement
    try {
        auto response = api.getIncomeStatement(isin, type, timePeriod, fs).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling FundamentalsApi->getIncomeStatement: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**isin** | utility::string_t | ISIN of the company | [required]
**type** | boost::optional&lt;utility::string_t&gt; | Report type. Allowed values: consolidated or standalone | [optional] pass `boost::none` to omit
**timePeriod** | boost::optional&lt;utility::string_t&gt; | Time period. Allowed values: yearly, quarterly | [optional] pass `boost::none` to omit
**fs** | boost::optional&lt;bool&gt; | Whether to include the full financial statement | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[IncomeStatementResponse](IncomeStatementResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getKeyRatios

> std::shared_ptr&lt;KeyRatiosResponse&gt; getKeyRatios(isin)

Get Key Ratios

Fetches key financial ratios for the given ISIN.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/FundamentalsApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    FundamentalsApi api(client);
    utility::string_t isin = utility::conversions::to_string_t("isin_example");

    // Get Key Ratios
    try {
        auto response = api.getKeyRatios(isin).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling FundamentalsApi->getKeyRatios: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**isin** | utility::string_t | ISIN of the company | [required]

### Return type

std::shared_ptr&lt;[KeyRatiosResponse](KeyRatiosResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getShareHoldings

> std::shared_ptr&lt;ShareHoldingsResponse&gt; getShareHoldings(isin)

Get Share Holdings

Fetches shareholding pattern for the given ISIN.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/FundamentalsApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    FundamentalsApi api(client);
    utility::string_t isin = utility::conversions::to_string_t("isin_example");

    // Get Share Holdings
    try {
        auto response = api.getShareHoldings(isin).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling FundamentalsApi->getShareHoldings: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**isin** | utility::string_t | ISIN of the company | [required]

### Return type

std::shared_ptr&lt;[ShareHoldingsResponse](ShareHoldingsResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)
