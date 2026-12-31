# upstox_client::api::USStocksOrderApi

All URIs are relative to *https://api.upstox.com*

Method | HTTP request | Description
------------- | ------------- | -------------
[**cancelUsOrder**](USStocksOrderApi.md#cancelusorder) | **DELETE** /v2/us/order/cancel | Cancel US stocks order
[**estimateUsOrder**](USStocksOrderApi.md#estimateusorder) | **POST** /v2/us/order/estimate | Estimate US stocks order charges
[**getUsOrderBook**](USStocksOrderApi.md#getusorderbook) | **GET** /v2/us/order/retrieve-all | Get US stocks order book
[**getUsOrderDetails**](USStocksOrderApi.md#getusorderdetails) | **GET** /v2/us/order/details | Get US stocks order details
[**placeUsOrder**](USStocksOrderApi.md#placeusorder) | **POST** /v2/us/order/place | Place US stocks order


## cancelUsOrder

> std::shared_ptr&lt;UsOrderResponse&gt; cancelUsOrder(orderId)

Cancel US stocks order

Cancels an open US stocks order.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/USStocksOrderApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    USStocksOrderApi api(client);
    utility::string_t orderId = utility::conversions::to_string_t("orderId_example");

    // Cancel US stocks order
    try {
        auto response = api.cancelUsOrder(orderId).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling USStocksOrderApi->cancelUsOrder: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**orderId** | utility::string_t | The order id to cancel | [required]

### Return type

std::shared_ptr&lt;[UsOrderResponse](UsOrderResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## estimateUsOrder

> std::shared_ptr&lt;UsOrderEstimateResponse&gt; estimateUsOrder(usOrderEstimateRequest)

Estimate US stocks order charges

Returns the brokerage, GST and US fees for an order before it is placed; nothing is placed. A market order is estimated at the price sent.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/USStocksOrderApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    USStocksOrderApi api(client);
    std::shared_ptr<UsOrderEstimateRequest> usOrderEstimateRequest = std::make_shared<UsOrderEstimateRequest>();

    // Estimate US stocks order charges
    try {
        auto response = api.estimateUsOrder(usOrderEstimateRequest).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling USStocksOrderApi->estimateUsOrder: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**usOrderEstimateRequest** | std::shared_ptr&lt;[UsOrderEstimateRequest](UsOrderEstimateRequest.md)&gt; |  | [required]

### Return type

std::shared_ptr&lt;[UsOrderEstimateResponse](UsOrderEstimateResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getUsOrderBook

> std::shared_ptr&lt;UsOrderBookResponse&gt; getUsOrderBook(tag)

Get US stocks order book

Returns the user's US stocks orders for the day, in every state; optionally only those with a tag.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/USStocksOrderApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    USStocksOrderApi api(client);
    boost::optional<utility::string_t> tag = utility::conversions::to_string_t("tag_example");

    // Get US stocks order book
    try {
        auto response = api.getUsOrderBook(tag).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling USStocksOrderApi->getUsOrderBook: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**tag** | boost::optional&lt;utility::string_t&gt; | Return only orders placed with this tag; exact, case-sensitive match | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[UsOrderBookResponse](UsOrderBookResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getUsOrderDetails

> std::shared_ptr&lt;UsOrderDetailsResponse&gt; getUsOrderDetails(orderId)

Get US stocks order details

Returns the latest state of one US stocks order.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/USStocksOrderApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    USStocksOrderApi api(client);
    utility::string_t orderId = utility::conversions::to_string_t("orderId_example");

    // Get US stocks order details
    try {
        auto response = api.getUsOrderDetails(orderId).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling USStocksOrderApi->getUsOrderDetails: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**orderId** | utility::string_t | The order id to fetch | [required]

### Return type

std::shared_ptr&lt;[UsOrderDetailsResponse](UsOrderDetailsResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## placeUsOrder

> std::shared_ptr&lt;UsOrderResponse&gt; placeUsOrder(usPlaceOrderRequest)

Place US stocks order

Places a market or limit order for a US stock, sized by quantity or by USD amount.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/USStocksOrderApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    USStocksOrderApi api(client);
    std::shared_ptr<UsPlaceOrderRequest> usPlaceOrderRequest = std::make_shared<UsPlaceOrderRequest>();

    // Place US stocks order
    try {
        auto response = api.placeUsOrder(usPlaceOrderRequest).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling USStocksOrderApi->placeUsOrder: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**usPlaceOrderRequest** | std::shared_ptr&lt;[UsPlaceOrderRequest](UsPlaceOrderRequest.md)&gt; |  | [required]

### Return type

std::shared_ptr&lt;[UsOrderResponse](UsOrderResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)
