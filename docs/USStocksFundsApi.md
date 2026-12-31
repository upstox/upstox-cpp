# upstox_client::api::USStocksFundsApi

All URIs are relative to *https://api.upstox.com*

Method | HTTP request | Description
------------- | ------------- | -------------
[**getUsFunds**](USStocksFundsApi.md#getusfunds) | **GET** /v2/us/funds | Get US stocks funds


## getUsFunds

> std::shared_ptr&lt;UsFundsResponse&gt; getUsFunds()

Get US stocks funds

Returns the user's US stocks wallet balance in USD.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/USStocksFundsApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    USStocksFundsApi api(client);

    // Get US stocks funds
    try {
        auto response = api.getUsFunds().get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling USStocksFundsApi->getUsFunds: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

This endpoint does not need any parameter.

### Return type

std::shared_ptr&lt;[UsFundsResponse](UsFundsResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)
