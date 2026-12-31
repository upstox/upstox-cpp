# upstox_client::api::PortfolioApi

All URIs are relative to *https://api.upstox.com*

Method | HTTP request | Description
------------- | ------------- | -------------
[**convertPositions**](PortfolioApi.md#convertpositions) | **PUT** /v2/portfolio/convert-position | Convert Positions
[**getHoldings**](PortfolioApi.md#getholdings) | **GET** /v2/portfolio/long-term-holdings | Get Holdings
[**getMtfPositions**](PortfolioApi.md#getmtfpositions) | **GET** /v3/portfolio/mtf-positions | Get MTF positions
[**getPositions**](PortfolioApi.md#getpositions) | **GET** /v2/portfolio/short-term-positions | Get Positions


## convertPositions

> std::shared_ptr&lt;ConvertPositionResponse&gt; convertPositions(convertPositionRequest)

Convert Positions

Convert the margin product of an open position

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/PortfolioApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    PortfolioApi api(client);
    std::shared_ptr<ConvertPositionRequest> convertPositionRequest = std::make_shared<ConvertPositionRequest>();

    // Convert Positions
    try {
        auto response = api.convertPositions(convertPositionRequest).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling PortfolioApi->convertPositions: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**convertPositionRequest** | std::shared_ptr&lt;[ConvertPositionRequest](ConvertPositionRequest.md)&gt; |  | [required]

### Return type

std::shared_ptr&lt;[ConvertPositionResponse](ConvertPositionResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getHoldings

> std::shared_ptr&lt;GetHoldingsResponse&gt; getHoldings()

Get Holdings

Fetches the holdings which the user has bought/sold in previous trading sessions.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/PortfolioApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    PortfolioApi api(client);

    // Get Holdings
    try {
        auto response = api.getHoldings().get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling PortfolioApi->getHoldings: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

This endpoint does not need any parameter.

### Return type

std::shared_ptr&lt;[GetHoldingsResponse](GetHoldingsResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getMtfPositions

> std::shared_ptr&lt;GetPositionResponse&gt; getMtfPositions()

Get MTF positions

This API allows you to get MTF positions.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/PortfolioApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    PortfolioApi api(client);

    // Get MTF positions
    try {
        auto response = api.getMtfPositions().get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling PortfolioApi->getMtfPositions: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

This endpoint does not need any parameter.

### Return type

std::shared_ptr&lt;[GetPositionResponse](GetPositionResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getPositions

> std::shared_ptr&lt;GetPositionResponse&gt; getPositions()

Get Positions

Fetches the current positions for the user for the current day.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/PortfolioApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    PortfolioApi api(client);

    // Get Positions
    try {
        auto response = api.getPositions().get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling PortfolioApi->getPositions: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

This endpoint does not need any parameter.

### Return type

std::shared_ptr&lt;[GetPositionResponse](GetPositionResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)
