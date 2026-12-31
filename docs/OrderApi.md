# upstox_client::api::OrderApi

All URIs are relative to *https://api.upstox.com*

Method | HTTP request | Description
------------- | ------------- | -------------
[**cancelMultiOrder**](OrderApi.md#cancelmultiorder) | **DELETE** /v2/order/multi/cancel | Cancel multi order
[**cancelOrder**](OrderApi.md#cancelorder) | **DELETE** /v2/order/cancel | Cancel order
[**exitPositions**](OrderApi.md#exitpositions) | **POST** /v2/order/positions/exit | Exit all positions
[**getOrderBook**](OrderApi.md#getorderbook) | **GET** /v2/order/retrieve-all | Get order book
[**getOrderDetails**](OrderApi.md#getorderdetails) | **GET** /v2/order/history | Get order history
[**getOrderStatus**](OrderApi.md#getorderstatus) | **GET** /v2/order/details | Get order details
[**getTradeHistory**](OrderApi.md#gettradehistory) | **GET** /v2/order/trades/get-trades-for-day | Get trades
[**getTradesByOrder**](OrderApi.md#gettradesbyorder) | **GET** /v2/order/trades | Get trades for order
[**modifyOrder**](OrderApi.md#modifyorder) | **PUT** /v2/order/modify | Modify order
[**placeMultiOrder**](OrderApi.md#placemultiorder) | **POST** /v2/order/multi/place | Place multi order
[**placeOrder**](OrderApi.md#placeorder) | **POST** /v2/order/place | Place order


## cancelMultiOrder

> std::shared_ptr&lt;CancelOrExitMultiOrderResponse&gt; cancelMultiOrder(tag, segment, xAlgoName)

Cancel multi order

API to cancel all the open or pending orders which can be applied to both AMO and regular orders.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/OrderApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    OrderApi api(client);
    boost::optional<utility::string_t> tag = utility::conversions::to_string_t("tag_example");
    boost::optional<utility::string_t> segment = utility::conversions::to_string_t("segment_example");
    boost::optional<utility::string_t> xAlgoName = utility::conversions::to_string_t("xAlgoName_example");

    // Cancel multi order
    try {
        auto response = api.cancelMultiOrder(tag, segment, xAlgoName).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling OrderApi->cancelMultiOrder: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**tag** | boost::optional&lt;utility::string_t&gt; | The tag associated with the orders for which the orders must be cancelled | [optional] pass `boost::none` to omit
**segment** | boost::optional&lt;utility::string_t&gt; | The segment for which the orders must be cancelled | [optional] pass `boost::none` to omit
**xAlgoName** | boost::optional&lt;utility::string_t&gt; | Algorithm name, used to track and manage orders | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[CancelOrExitMultiOrderResponse](CancelOrExitMultiOrderResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## cancelOrder

> std::shared_ptr&lt;CancelOrderResponse&gt; cancelOrder(orderId, xAlgoName)

Cancel order

Cancel order API can be used for two purposes: Cancelling an open order which could be an AMO or a normal order It is also used to EXIT a CO or OCO(bracket order)

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/OrderApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    OrderApi api(client);
    utility::string_t orderId = utility::conversions::to_string_t("orderId_example");
    boost::optional<utility::string_t> xAlgoName = utility::conversions::to_string_t("xAlgoName_example");

    // Cancel order
    try {
        auto response = api.cancelOrder(orderId, xAlgoName).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling OrderApi->cancelOrder: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**orderId** | utility::string_t | The order ID for which the order must be cancelled | [required]
**xAlgoName** | boost::optional&lt;utility::string_t&gt; | Algorithm name, used to track and manage orders | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[CancelOrderResponse](CancelOrderResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## exitPositions

> std::shared_ptr&lt;CancelOrExitMultiOrderResponse&gt; exitPositions(tag, segment, xAlgoName)

Exit all positions

This API provides the functionality to exit all the positions

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/OrderApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    OrderApi api(client);
    boost::optional<utility::string_t> tag = utility::conversions::to_string_t("tag_example");
    boost::optional<utility::string_t> segment = utility::conversions::to_string_t("segment_example");
    boost::optional<utility::string_t> xAlgoName = utility::conversions::to_string_t("xAlgoName_example");

    // Exit all positions
    try {
        auto response = api.exitPositions(tag, segment, xAlgoName).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling OrderApi->exitPositions: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**tag** | boost::optional&lt;utility::string_t&gt; | The tag associated with the positions for which the positions must be exit | [optional] pass `boost::none` to omit
**segment** | boost::optional&lt;utility::string_t&gt; | The segment for which the positions must be exit | [optional] pass `boost::none` to omit
**xAlgoName** | boost::optional&lt;utility::string_t&gt; | Algorithm name, used to track and manage orders | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[CancelOrExitMultiOrderResponse](CancelOrExitMultiOrderResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getOrderBook

> std::shared_ptr&lt;GetOrderBookResponse&gt; getOrderBook()

Get order book

This API provides the list of orders placed by the user. The orders placed by the user is transient for a day and is cleared by the end of the trading session. This API returns all states of the orders, namely, open, pending, and filled ones.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/OrderApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    OrderApi api(client);

    // Get order book
    try {
        auto response = api.getOrderBook().get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling OrderApi->getOrderBook: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

This endpoint does not need any parameter.

### Return type

std::shared_ptr&lt;[GetOrderBookResponse](GetOrderBookResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getOrderDetails

> std::shared_ptr&lt;GetOrderResponse&gt; getOrderDetails(orderId, tag)

Get order history

This API provides the details of the particular order the user has placed. The orders placed by the user is transient for a day and are cleared by the end of the trading session. This API returns all states of the orders, namely, open, pending, and filled ones.  The order history can be requested either using order_id or tag.  If both the options are passed, the history of the order which precisely matches both the order_id and tag will be returned in the response.  If only the tag is passed, the history of all the associated orders which matches the tag will be shared in the response.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/OrderApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    OrderApi api(client);
    boost::optional<utility::string_t> orderId = utility::conversions::to_string_t("orderId_example");
    boost::optional<utility::string_t> tag = utility::conversions::to_string_t("tag_example");

    // Get order history
    try {
        auto response = api.getOrderDetails(orderId, tag).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling OrderApi->getOrderDetails: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**orderId** | boost::optional&lt;utility::string_t&gt; | The order reference ID for which the order history is required | [optional] pass `boost::none` to omit
**tag** | boost::optional&lt;utility::string_t&gt; | The unique tag of the order for which the order history is being requested | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[GetOrderResponse](GetOrderResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getOrderStatus

> std::shared_ptr&lt;GetOrderDetailsResponse&gt; getOrderStatus(orderId)

Get order details

This API provides the recent detail of the particular order the user has placed. The orders placed by the user is transient for a day and are cleared by the end of the trading session.\\n\\nThe order details can be requested using order_id.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/OrderApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    OrderApi api(client);
    boost::optional<utility::string_t> orderId = utility::conversions::to_string_t("orderId_example");

    // Get order details
    try {
        auto response = api.getOrderStatus(orderId).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling OrderApi->getOrderStatus: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**orderId** | boost::optional&lt;utility::string_t&gt; | The order reference ID for which the order details is required | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[GetOrderDetailsResponse](GetOrderDetailsResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getTradeHistory

> std::shared_ptr&lt;GetTradeResponse&gt; getTradeHistory()

Get trades

Retrieve the trades executed for the day

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/OrderApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    OrderApi api(client);

    // Get trades
    try {
        auto response = api.getTradeHistory().get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling OrderApi->getTradeHistory: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

This endpoint does not need any parameter.

### Return type

std::shared_ptr&lt;[GetTradeResponse](GetTradeResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getTradesByOrder

> std::shared_ptr&lt;GetTradeResponse&gt; getTradesByOrder(orderId)

Get trades for order

Retrieve the trades executed for an order

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/OrderApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    OrderApi api(client);
    utility::string_t orderId = utility::conversions::to_string_t("orderId_example");

    // Get trades for order
    try {
        auto response = api.getTradesByOrder(orderId).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling OrderApi->getTradesByOrder: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**orderId** | utility::string_t | The order ID for which the order to get order trades | [required]

### Return type

std::shared_ptr&lt;[GetTradeResponse](GetTradeResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## modifyOrder

> std::shared_ptr&lt;ModifyOrderResponse&gt; modifyOrder(modifyOrderRequest, xAlgoName)

Modify order

This API allows you to modify an order. For modification orderId is mandatory. With orderId you need to send the optional parameter which needs to be modified. In case the optional parameters aren't sent, the default will be considered from the original order

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/OrderApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    OrderApi api(client);
    std::shared_ptr<ModifyOrderRequest> modifyOrderRequest = std::make_shared<ModifyOrderRequest>();
    boost::optional<utility::string_t> xAlgoName = utility::conversions::to_string_t("xAlgoName_example");

    // Modify order
    try {
        auto response = api.modifyOrder(modifyOrderRequest, xAlgoName).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling OrderApi->modifyOrder: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**modifyOrderRequest** | std::shared_ptr&lt;[ModifyOrderRequest](ModifyOrderRequest.md)&gt; |  | [required]
**xAlgoName** | boost::optional&lt;utility::string_t&gt; | Algorithm name, used to track and manage orders | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[ModifyOrderResponse](ModifyOrderResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## placeMultiOrder

> std::shared_ptr&lt;MultiOrderResponse&gt; placeMultiOrder(multiOrderRequest, origin, xAlgoName)

Place multi order

This API allows you to place multiple orders to the exchange via Upstox.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/OrderApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    OrderApi api(client);
    std::vector<std::shared_ptr<MultiOrderRequest>> multiOrderRequest = {std::make_shared<MultiOrderRequest>()};
    boost::optional<utility::string_t> origin = utility::conversions::to_string_t("origin_example");
    boost::optional<utility::string_t> xAlgoName = utility::conversions::to_string_t("xAlgoName_example");

    // Place multi order
    try {
        auto response = api.placeMultiOrder(multiOrderRequest, origin, xAlgoName).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling OrderApi->placeMultiOrder: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**multiOrderRequest** | std::vector&lt;std::shared_ptr&lt;[MultiOrderRequest](MultiOrderRequest.md)&gt;&gt; |  | [required]
**origin** | boost::optional&lt;utility::string_t&gt; |  | [optional] pass `boost::none` to omit
**xAlgoName** | boost::optional&lt;utility::string_t&gt; | Algorithm name, used to track and manage orders | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[MultiOrderResponse](MultiOrderResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## placeOrder

> std::shared_ptr&lt;PlaceOrderResponse&gt; placeOrder(placeOrderRequest, xAlgoName)

Place order

This API allows you to place an order to the exchange via Upstox.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/OrderApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    OrderApi api(client);
    std::shared_ptr<PlaceOrderRequest> placeOrderRequest = std::make_shared<PlaceOrderRequest>();
    boost::optional<utility::string_t> xAlgoName = utility::conversions::to_string_t("xAlgoName_example");

    // Place order
    try {
        auto response = api.placeOrder(placeOrderRequest, xAlgoName).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling OrderApi->placeOrder: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**placeOrderRequest** | std::shared_ptr&lt;[PlaceOrderRequest](PlaceOrderRequest.md)&gt; |  | [required]
**xAlgoName** | boost::optional&lt;utility::string_t&gt; | Algorithm name, used to track and manage orders | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[PlaceOrderResponse](PlaceOrderResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)
