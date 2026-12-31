# upstox_client::api::OrderV3Api

All URIs are relative to *https://api.upstox.com*

Method | HTTP request | Description
------------- | ------------- | -------------
[**cancelGTTOrder**](OrderV3Api.md#cancelgttorder) | **DELETE** /v3/order/gtt/cancel | Cancel GTT order
[**cancelOrder**](OrderV3Api.md#cancelorder) | **DELETE** /v3/order/cancel | 
[**getGttOrderDetails**](OrderV3Api.md#getgttorderdetails) | **GET** /v3/order/gtt | Get GTT order details
[**modifyGTTOrder**](OrderV3Api.md#modifygttorder) | **PUT** /v3/order/gtt/modify | Modify GTT order
[**modifyOrder**](OrderV3Api.md#modifyorder) | **PUT** /v3/order/modify | 
[**placeGTTOrder**](OrderV3Api.md#placegttorder) | **POST** /v3/order/gtt/place | Place GTT order
[**placeOrder**](OrderV3Api.md#placeorder) | **POST** /v3/order/place | 


## cancelGTTOrder

> std::shared_ptr&lt;GttTriggerOrderResponse&gt; cancelGTTOrder(gttCancelOrderRequest, origin, xAlgoName)

Cancel GTT order

This API allows you to cancel GTT orders.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/OrderV3Api.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    OrderV3Api api(client);
    std::shared_ptr<GttCancelOrderRequest> gttCancelOrderRequest = std::make_shared<GttCancelOrderRequest>();
    boost::optional<utility::string_t> origin = utility::conversions::to_string_t("origin_example");
    boost::optional<utility::string_t> xAlgoName = utility::conversions::to_string_t("xAlgoName_example");

    // Cancel GTT order
    try {
        auto response = api.cancelGTTOrder(gttCancelOrderRequest, origin, xAlgoName).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling OrderV3Api->cancelGTTOrder: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**gttCancelOrderRequest** | std::shared_ptr&lt;[GttCancelOrderRequest](GttCancelOrderRequest.md)&gt; |  | [required]
**origin** | boost::optional&lt;utility::string_t&gt; |  | [optional] pass `boost::none` to omit
**xAlgoName** | boost::optional&lt;utility::string_t&gt; | Algorithm name, used to track and manage orders | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[GttTriggerOrderResponse](GttTriggerOrderResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## cancelOrder

> std::shared_ptr&lt;CancelOrderV3Response&gt; cancelOrder(orderId, xAlgoName)

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/OrderV3Api.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    OrderV3Api api(client);
    utility::string_t orderId = utility::conversions::to_string_t("orderId_example");
    boost::optional<utility::string_t> xAlgoName = utility::conversions::to_string_t("xAlgoName_example");

    // cancelOrder
    try {
        auto response = api.cancelOrder(orderId, xAlgoName).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling OrderV3Api->cancelOrder: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**orderId** | utility::string_t |  | [required]
**xAlgoName** | boost::optional&lt;utility::string_t&gt; | Algorithm name, used to track and manage orders | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[CancelOrderV3Response](CancelOrderV3Response.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getGttOrderDetails

> std::shared_ptr&lt;GetGttOrderResponse&gt; getGttOrderDetails(gttOrderId)

Get GTT order details

GTT_ORDER_DESCRIPTION

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/OrderV3Api.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    OrderV3Api api(client);
    boost::optional<utility::string_t> gttOrderId = utility::conversions::to_string_t("gttOrderId_example");

    // Get GTT order details
    try {
        auto response = api.getGttOrderDetails(gttOrderId).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling OrderV3Api->getGttOrderDetails: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**gttOrderId** | boost::optional&lt;utility::string_t&gt; | Unique identifier of the GTT order for which the order history is required | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[GetGttOrderResponse](GetGttOrderResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## modifyGTTOrder

> std::shared_ptr&lt;GttTriggerOrderResponse&gt; modifyGTTOrder(gttModifyOrderRequest, origin, xAlgoName)

Modify GTT order

This API allows you to modify GTT orders.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/OrderV3Api.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    OrderV3Api api(client);
    std::shared_ptr<GttModifyOrderRequest> gttModifyOrderRequest = std::make_shared<GttModifyOrderRequest>();
    boost::optional<utility::string_t> origin = utility::conversions::to_string_t("origin_example");
    boost::optional<utility::string_t> xAlgoName = utility::conversions::to_string_t("xAlgoName_example");

    // Modify GTT order
    try {
        auto response = api.modifyGTTOrder(gttModifyOrderRequest, origin, xAlgoName).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling OrderV3Api->modifyGTTOrder: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**gttModifyOrderRequest** | std::shared_ptr&lt;[GttModifyOrderRequest](GttModifyOrderRequest.md)&gt; |  | [required]
**origin** | boost::optional&lt;utility::string_t&gt; |  | [optional] pass `boost::none` to omit
**xAlgoName** | boost::optional&lt;utility::string_t&gt; | Algorithm name, used to track and manage orders | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[GttTriggerOrderResponse](GttTriggerOrderResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## modifyOrder

> std::shared_ptr&lt;ModifyOrderV3Response&gt; modifyOrder(modifyOrderRequest, xAlgoName)

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/OrderV3Api.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    OrderV3Api api(client);
    std::shared_ptr<ModifyOrderRequest> modifyOrderRequest = std::make_shared<ModifyOrderRequest>();
    boost::optional<utility::string_t> xAlgoName = utility::conversions::to_string_t("xAlgoName_example");

    // modifyOrder
    try {
        auto response = api.modifyOrder(modifyOrderRequest, xAlgoName).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling OrderV3Api->modifyOrder: " << e.what() << std::endl;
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

std::shared_ptr&lt;[ModifyOrderV3Response](ModifyOrderV3Response.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## placeGTTOrder

> std::shared_ptr&lt;GttTriggerOrderResponse&gt; placeGTTOrder(gttPlaceOrderRequest, origin, xAlgoName)

Place GTT order

This API allows you to place GTT orders.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/OrderV3Api.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    OrderV3Api api(client);
    std::shared_ptr<GttPlaceOrderRequest> gttPlaceOrderRequest = std::make_shared<GttPlaceOrderRequest>();
    boost::optional<utility::string_t> origin = utility::conversions::to_string_t("origin_example");
    boost::optional<utility::string_t> xAlgoName = utility::conversions::to_string_t("xAlgoName_example");

    // Place GTT order
    try {
        auto response = api.placeGTTOrder(gttPlaceOrderRequest, origin, xAlgoName).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling OrderV3Api->placeGTTOrder: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**gttPlaceOrderRequest** | std::shared_ptr&lt;[GttPlaceOrderRequest](GttPlaceOrderRequest.md)&gt; |  | [required]
**origin** | boost::optional&lt;utility::string_t&gt; |  | [optional] pass `boost::none` to omit
**xAlgoName** | boost::optional&lt;utility::string_t&gt; | Algorithm name, used to track and manage orders | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[GttTriggerOrderResponse](GttTriggerOrderResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## placeOrder

> std::shared_ptr&lt;PlaceOrderV3Response&gt; placeOrder(placeOrderV3Request, xAlgoName)

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/OrderV3Api.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    OrderV3Api api(client);
    std::shared_ptr<PlaceOrderV3Request> placeOrderV3Request = std::make_shared<PlaceOrderV3Request>();
    boost::optional<utility::string_t> xAlgoName = utility::conversions::to_string_t("xAlgoName_example");

    // placeOrder
    try {
        auto response = api.placeOrder(placeOrderV3Request, xAlgoName).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling OrderV3Api->placeOrder: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**placeOrderV3Request** | std::shared_ptr&lt;[PlaceOrderV3Request](PlaceOrderV3Request.md)&gt; |  | [required]
**xAlgoName** | boost::optional&lt;utility::string_t&gt; | Algorithm name, used to track and manage orders | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[PlaceOrderV3Response](PlaceOrderV3Response.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)
