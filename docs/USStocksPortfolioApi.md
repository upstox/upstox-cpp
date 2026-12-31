# upstox_client::api::USStocksPortfolioApi

All URIs are relative to *https://api.upstox.com*

Method | HTTP request | Description
------------- | ------------- | -------------
[**getUsHoldings**](USStocksPortfolioApi.md#getusholdings) | **GET** /v2/us/portfolio/holdings | Get US stocks holdings


## getUsHoldings

> std::shared_ptr&lt;UsHoldingsResponse&gt; getUsHoldings()

Get US stocks holdings

Returns the user's US stocks holdings.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/USStocksPortfolioApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    USStocksPortfolioApi api(client);

    // Get US stocks holdings
    try {
        auto response = api.getUsHoldings().get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling USStocksPortfolioApi->getUsHoldings: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

This endpoint does not need any parameter.

### Return type

std::shared_ptr&lt;[UsHoldingsResponse](UsHoldingsResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)
