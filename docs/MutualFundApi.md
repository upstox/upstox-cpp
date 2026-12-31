# upstox_client::api::MutualFundApi

All URIs are relative to *https://api.upstox.com*

Method | HTTP request | Description
------------- | ------------- | -------------
[**getMutualFundHoldings**](MutualFundApi.md#getmutualfundholdings) | **GET** /v2/mf/holdings | Get mutual fund holdings
[**getMutualFundOrder**](MutualFundApi.md#getmutualfundorder) | **GET** /v2/mf/orders/{order_id} | Get mutual fund order by id
[**getMutualFundOrders**](MutualFundApi.md#getmutualfundorders) | **GET** /v2/mf/orders | Get mutual fund orders
[**getMutualFundSips**](MutualFundApi.md#getmutualfundsips) | **GET** /v2/mf/sips | Get mutual fund SIPs


## getMutualFundHoldings

> std::shared_ptr&lt;GetMutualFundHoldingsResponse&gt; getMutualFundHoldings()

Get mutual fund holdings

Returns mutual fund holdings for the authenticated user.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/MutualFundApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    MutualFundApi api(client);

    // Get mutual fund holdings
    try {
        auto response = api.getMutualFundHoldings().get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling MutualFundApi->getMutualFundHoldings: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

This endpoint does not need any parameter.

### Return type

std::shared_ptr&lt;[GetMutualFundHoldingsResponse](GetMutualFundHoldingsResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getMutualFundOrder

> std::shared_ptr&lt;GetMutualFundOrderDetailsResponse&gt; getMutualFundOrder(orderId)

Get mutual fund order by id

Returns a single mutual fund order by order id.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/MutualFundApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    MutualFundApi api(client);
    utility::string_t orderId = utility::conversions::to_string_t("orderId_example");

    // Get mutual fund order by id
    try {
        auto response = api.getMutualFundOrder(orderId).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling MutualFundApi->getMutualFundOrder: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**orderId** | utility::string_t | Mutual fund order id | [required]

### Return type

std::shared_ptr&lt;[GetMutualFundOrderDetailsResponse](GetMutualFundOrderDetailsResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getMutualFundOrders

> std::shared_ptr&lt;GetMutualFundOrdersResponse&gt; getMutualFundOrders(status, transactionType, pageNumber, records)

Get mutual fund orders

Returns mutual fund orders from the last 7 days for the authenticated user.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/MutualFundApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    MutualFundApi api(client);
    boost::optional<utility::string_t> status = utility::conversions::to_string_t("status_example");
    boost::optional<utility::string_t> transactionType = utility::conversions::to_string_t("transactionType_example");
    boost::optional<int32_t> pageNumber = 56;
    boost::optional<int32_t> records = 56;

    // Get mutual fund orders
    try {
        auto response = api.getMutualFundOrders(status, transactionType, pageNumber, records).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling MutualFundApi->getMutualFundOrders: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**status** | boost::optional&lt;utility::string_t&gt; | Mutual fund order status | [optional] pass `boost::none` to omit
**transactionType** | boost::optional&lt;utility::string_t&gt; | Mutual fund order transaction type | [optional] pass `boost::none` to omit
**pageNumber** | boost::optional&lt;int32_t&gt; | Page number for pagination. | [optional] pass `boost::none` to omit
**records** | boost::optional&lt;int32_t&gt; | no of records in a single page | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[GetMutualFundOrdersResponse](GetMutualFundOrdersResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getMutualFundSips

> std::shared_ptr&lt;GetMutualFundSipsResponse&gt; getMutualFundSips(pageNumber, records)

Get mutual fund SIPs

Returns active and paused SIP orders for the authenticated user.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/MutualFundApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    MutualFundApi api(client);
    boost::optional<int32_t> pageNumber = 56;
    boost::optional<int32_t> records = 56;

    // Get mutual fund SIPs
    try {
        auto response = api.getMutualFundSips(pageNumber, records).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling MutualFundApi->getMutualFundSips: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**pageNumber** | boost::optional&lt;int32_t&gt; | Page number for pagination. | [optional] pass `boost::none` to omit
**records** | boost::optional&lt;int32_t&gt; | no of records in a single page | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[GetMutualFundSipsResponse](GetMutualFundSipsResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)
