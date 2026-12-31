# upstox_client::api::ChargeApi

All URIs are relative to *https://api.upstox.com*

Method | HTTP request | Description
------------- | ------------- | -------------
[**getBrokerage**](ChargeApi.md#getbrokerage) | **GET** /v2/charges/brokerage | Brokerage details
[**postMargin**](ChargeApi.md#postmargin) | **POST** /v2/charges/margin | Calculate Margin


## getBrokerage

> std::shared_ptr&lt;GetBrokerageResponse&gt; getBrokerage(instrumentToken, quantity, product, transactionType, price)

Brokerage details

Compute Brokerage Charges

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/ChargeApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    ChargeApi api(client);
    utility::string_t instrumentToken = utility::conversions::to_string_t("instrumentToken_example");
    int32_t quantity = 56;
    utility::string_t product = utility::conversions::to_string_t("product_example");
    utility::string_t transactionType = utility::conversions::to_string_t("transactionType_example");
    double price = 3.4;

    // Brokerage details
    try {
        auto response = api.getBrokerage(instrumentToken, quantity, product, transactionType, price).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling ChargeApi->getBrokerage: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**instrumentToken** | utility::string_t | Key of the instrument | [required]
**quantity** | int32_t | Quantity with which the order is to be placed | [required]
**product** | utility::string_t | Product with which the order is to be placed | [required]
**transactionType** | utility::string_t | Indicates whether its a BUY or SELL order | [required]
**price** | double | Price with which the order is to be placed | [required]

### Return type

std::shared_ptr&lt;[GetBrokerageResponse](GetBrokerageResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## postMargin

> std::shared_ptr&lt;PostMarginResponse&gt; postMargin(marginRequest)

Calculate Margin

Compute Margin

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/ChargeApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    ChargeApi api(client);
    std::shared_ptr<MarginRequest> marginRequest = std::make_shared<MarginRequest>();

    // Calculate Margin
    try {
        auto response = api.postMargin(marginRequest).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling ChargeApi->postMargin: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**marginRequest** | std::shared_ptr&lt;[MarginRequest](MarginRequest.md)&gt; |  | [required]

### Return type

std::shared_ptr&lt;[PostMarginResponse](PostMarginResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)
