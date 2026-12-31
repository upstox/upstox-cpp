# upstox_client::api::IPOApi

All URIs are relative to *https://api.upstox.com*

Method | HTTP request | Description
------------- | ------------- | -------------
[**applyForIpo**](IPOApi.md#applyforipo) | **POST** /v2/ipos/orders | Apply for IPO
[**cancelIpoOrder**](IPOApi.md#cancelipoorder) | **DELETE** /v2/ipos/orders/{order_id} | Cancel IPO Order
[**getIpoDetails**](IPOApi.md#getipodetails) | **GET** /v2/ipos/{id} | Get IPO Details
[**getIpoListing**](IPOApi.md#getipolisting) | **GET** /v2/ipos | Get IPO Listing
[**getIpoOrderById**](IPOApi.md#getipoorderbyid) | **GET** /v2/ipos/orders/{order_id} | Get IPO Order
[**getIpoOrders**](IPOApi.md#getipoorders) | **GET** /v2/ipos/orders | Get IPO Orders


## applyForIpo

> std::shared_ptr&lt;IpoApplyResponse&gt; applyForIpo(ipoApplyRequest)

Apply for IPO

Places an IPO application for the authenticated user.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/IPOApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    IPOApi api(client);
    std::shared_ptr<IpoApplyRequest> ipoApplyRequest = std::make_shared<IpoApplyRequest>();

    // Apply for IPO
    try {
        auto response = api.applyForIpo(ipoApplyRequest).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling IPOApi->applyForIpo: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**ipoApplyRequest** | std::shared_ptr&lt;[IpoApplyRequest](IpoApplyRequest.md)&gt; |  | [required]

### Return type

std::shared_ptr&lt;[IpoApplyResponse](IpoApplyResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## cancelIpoOrder

> std::shared_ptr&lt;IpoCancelResponse&gt; cancelIpoOrder(orderId)

Cancel IPO Order

Cancels/deletes an IPO order of the authenticated user by order id.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/IPOApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    IPOApi api(client);
    utility::string_t orderId = utility::conversions::to_string_t("orderId_example");

    // Cancel IPO Order
    try {
        auto response = api.cancelIpoOrder(orderId).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling IPOApi->cancelIpoOrder: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**orderId** | utility::string_t | IPO application id, as returned in `order_id` by the apply and orders APIs | [required]

### Return type

std::shared_ptr&lt;[IpoCancelResponse](IpoCancelResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getIpoDetails

> std::shared_ptr&lt;IpoDetailsResponse&gt; getIpoDetails(id)

Get IPO Details

Fetches detailed information for an IPO by its slug ID.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/IPOApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    IPOApi api(client);
    utility::string_t id = utility::conversions::to_string_t("id_example");

    // Get IPO Details
    try {
        auto response = api.getIpoDetails(id).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling IPOApi->getIpoDetails: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**id** | utility::string_t | IPO id (slug), as returned in `id` by the IPO listing API | [required]

### Return type

std::shared_ptr&lt;[IpoDetailsResponse](IpoDetailsResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getIpoListing

> std::shared_ptr&lt;IpoListingResponse&gt; getIpoListing(status, issueType, pageNumber, records)

Get IPO Listing

Fetches list of IPOs filtered by status.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/IPOApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    IPOApi api(client);
    boost::optional<utility::string_t> status = utility::conversions::to_string_t("status_example");
    boost::optional<utility::string_t> issueType = utility::conversions::to_string_t("issueType_example");
    boost::optional<utility::string_t> pageNumber = utility::conversions::to_string_t("pageNumber_example");
    boost::optional<utility::string_t> records = utility::conversions::to_string_t("records_example");

    // Get IPO Listing
    try {
        auto response = api.getIpoListing(status, issueType, pageNumber, records).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling IPOApi->getIpoListing: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**status** | boost::optional&lt;utility::string_t&gt; | IPO status to filter by | [optional] pass `boost::none` to omit
**issueType** | boost::optional&lt;utility::string_t&gt; | Issue type filter. `regular` is a mainboard issue. Returns both when omitted | [optional] pass `boost::none` to omit
**pageNumber** | boost::optional&lt;utility::string_t&gt; | Page number, starting at 1 | [optional] pass `boost::none` to omit
**records** | boost::optional&lt;utility::string_t&gt; | Number of records per page | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[IpoListingResponse](IpoListingResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getIpoOrderById

> std::shared_ptr&lt;IpoOrderDetailResponse&gt; getIpoOrderById(orderId)

Get IPO Order

Fetches a single IPO order of the authenticated user by order id.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/IPOApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    IPOApi api(client);
    utility::string_t orderId = utility::conversions::to_string_t("orderId_example");

    // Get IPO Order
    try {
        auto response = api.getIpoOrderById(orderId).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling IPOApi->getIpoOrderById: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**orderId** | utility::string_t | IPO application id, as returned in `order_id` by the apply and orders APIs | [required]

### Return type

std::shared_ptr&lt;[IpoOrderDetailResponse](IpoOrderDetailResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getIpoOrders

> std::shared_ptr&lt;IpoOrderResponse&gt; getIpoOrders(pageNumber, records)

Get IPO Orders

Fetches the authenticated user's IPO orders/applications.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/IPOApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    IPOApi api(client);
    boost::optional<utility::string_t> pageNumber = utility::conversions::to_string_t("pageNumber_example");
    boost::optional<utility::string_t> records = utility::conversions::to_string_t("records_example");

    // Get IPO Orders
    try {
        auto response = api.getIpoOrders(pageNumber, records).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling IPOApi->getIpoOrders: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**pageNumber** | boost::optional&lt;utility::string_t&gt; | Page number, starting at 1 | [optional] pass `boost::none` to omit
**records** | boost::optional&lt;utility::string_t&gt; | Number of records per page | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[IpoOrderResponse](IpoOrderResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)
