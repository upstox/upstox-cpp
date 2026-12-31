# upstox_client::api::WebsocketApi

All URIs are relative to *https://api.upstox.com*

Method | HTTP request | Description
------------- | ------------- | -------------
[**getMarketDataFeed**](WebsocketApi.md#getmarketdatafeed) | **GET** /v2/feed/market-data-feed | Market Data Feed
[**getMarketDataFeedAuthorize**](WebsocketApi.md#getmarketdatafeedauthorize) | **GET** /v2/feed/market-data-feed/authorize | Market Data Feed Authorize
[**getMarketDataFeedAuthorizeV3**](WebsocketApi.md#getmarketdatafeedauthorizev3) | **GET** /v3/feed/market-data-feed/authorize | Market Data Feed Authorize (V3)
[**getMarketDataFeedV3**](WebsocketApi.md#getmarketdatafeedv3) | **GET** /v3/feed/market-data-feed | Market Data Feed (V3)
[**getPortfolioStreamFeed**](WebsocketApi.md#getportfoliostreamfeed) | **GET** /v2/feed/portfolio-stream-feed | Portfolio Stream Feed
[**getPortfolioStreamFeedAuthorize**](WebsocketApi.md#getportfoliostreamfeedauthorize) | **GET** /v2/feed/portfolio-stream-feed/authorize | Portfolio Stream Feed Authorize


## getMarketDataFeed

> void getMarketDataFeed()

Market Data Feed

This API redirects the client to the respective socket endpoint to receive Market updates.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/WebsocketApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    WebsocketApi api(client);

    // Market Data Feed
    try {
        api.getMarketDataFeed().get();
        std::cout << "getMarketDataFeed succeeded" << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling WebsocketApi->getMarketDataFeed: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

This endpoint does not need any parameter.

### Return type

void

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getMarketDataFeedAuthorize

> std::shared_ptr&lt;WebsocketAuthRedirectResponse&gt; getMarketDataFeedAuthorize()

Market Data Feed Authorize

This API provides the functionality to retrieve the socket endpoint URI for Market updates.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/WebsocketApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    WebsocketApi api(client);

    // Market Data Feed Authorize
    try {
        auto response = api.getMarketDataFeedAuthorize().get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling WebsocketApi->getMarketDataFeedAuthorize: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

This endpoint does not need any parameter.

### Return type

std::shared_ptr&lt;[WebsocketAuthRedirectResponse](WebsocketAuthRedirectResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getMarketDataFeedAuthorizeV3

> std::shared_ptr&lt;WebsocketAuthRedirectResponse&gt; getMarketDataFeedAuthorizeV3()

Market Data Feed Authorize (V3)

This API provides the functionality to retrieve the socket endpoint URI for Market updates.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/WebsocketApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    WebsocketApi api(client);

    // Market Data Feed Authorize (V3)
    try {
        auto response = api.getMarketDataFeedAuthorizeV3().get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling WebsocketApi->getMarketDataFeedAuthorizeV3: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

This endpoint does not need any parameter.

### Return type

std::shared_ptr&lt;[WebsocketAuthRedirectResponse](WebsocketAuthRedirectResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getMarketDataFeedV3

> void getMarketDataFeedV3()

Market Data Feed (V3)

This API redirects the client to the respective socket endpoint to receive Market updates.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/WebsocketApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    WebsocketApi api(client);

    // Market Data Feed (V3)
    try {
        api.getMarketDataFeedV3().get();
        std::cout << "getMarketDataFeedV3 succeeded" << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling WebsocketApi->getMarketDataFeedV3: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

This endpoint does not need any parameter.

### Return type

void

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getPortfolioStreamFeed

> void getPortfolioStreamFeed(updateTypes)

Portfolio Stream Feed

This API redirects the client to the respective socket endpoint to receive Portfolio updates.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/WebsocketApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    WebsocketApi api(client);
    boost::optional<utility::string_t> updateTypes = utility::conversions::to_string_t("updateTypes_example");

    // Portfolio Stream Feed
    try {
        api.getPortfolioStreamFeed(updateTypes).get();
        std::cout << "getPortfolioStreamFeed succeeded" << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling WebsocketApi->getPortfolioStreamFeed: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**updateTypes** | boost::optional&lt;utility::string_t&gt; | Identifiers separated by commas denote the types of updates to receive. | [optional] pass `boost::none` to omit

### Return type

void

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getPortfolioStreamFeedAuthorize

> std::shared_ptr&lt;WebsocketAuthRedirectResponse&gt; getPortfolioStreamFeedAuthorize(updateTypes)

Portfolio Stream Feed Authorize

This API provides the functionality to retrieve the socket endpoint URI for Portfolio updates.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/WebsocketApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    WebsocketApi api(client);
    boost::optional<utility::string_t> updateTypes = utility::conversions::to_string_t("updateTypes_example");

    // Portfolio Stream Feed Authorize
    try {
        auto response = api.getPortfolioStreamFeedAuthorize(updateTypes).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling WebsocketApi->getPortfolioStreamFeedAuthorize: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**updateTypes** | boost::optional&lt;utility::string_t&gt; | Identifiers separated by commas denote the types of updates to receive. | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[WebsocketAuthRedirectResponse](WebsocketAuthRedirectResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)
