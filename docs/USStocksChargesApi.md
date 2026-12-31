# upstox_client::api::USStocksChargesApi

All URIs are relative to *https://api.upstox.com*

Method | HTTP request | Description
------------- | ------------- | -------------
[**calculateUsMargin**](USStocksChargesApi.md#calculateusmargin) | **POST** /v2/us/charges/margin | Calculate US stocks margin


## calculateUsMargin

> std::shared_ptr&lt;UsMarginResponse&gt; calculateUsMargin(usMarginRequest)

Calculate US stocks margin

Returns the margin up to 20 orders require (trade value + brokerage + GST for a buy), the buying power available, any shortfall, and whether it is sufficient. Takes order estimate bodies; nothing is placed. A market order is valued at the last traded price. No leverage is offered on US stocks.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/USStocksChargesApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    USStocksChargesApi api(client);
    std::shared_ptr<UsMarginRequest> usMarginRequest = std::make_shared<UsMarginRequest>();

    // Calculate US stocks margin
    try {
        auto response = api.calculateUsMargin(usMarginRequest).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling USStocksChargesApi->calculateUsMargin: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**usMarginRequest** | std::shared_ptr&lt;[UsMarginRequest](UsMarginRequest.md)&gt; |  | [required]

### Return type

std::shared_ptr&lt;[UsMarginResponse](UsMarginResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)
