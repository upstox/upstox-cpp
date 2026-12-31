# upstox_client::api::OptionsApi

All URIs are relative to *https://api.upstox.com*

Method | HTTP request | Description
------------- | ------------- | -------------
[**getOptionContracts**](OptionsApi.md#getoptioncontracts) | **GET** /v2/option/contract | Get option contracts
[**getPutCallOptionChain**](OptionsApi.md#getputcalloptionchain) | **GET** /v2/option/chain | Get option chain


## getOptionContracts

> std::shared_ptr&lt;GetOptionContractResponse&gt; getOptionContracts(instrumentKey, expiryDate)

Get option contracts

This API provides the functionality to retrieve the option contracts

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/OptionsApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    OptionsApi api(client);
    utility::string_t instrumentKey = utility::conversions::to_string_t("instrumentKey_example");
    boost::optional<utility::string_t> expiryDate = utility::conversions::to_string_t("expiryDate_example");

    // Get option contracts
    try {
        auto response = api.getOptionContracts(instrumentKey, expiryDate).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling OptionsApi->getOptionContracts: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**instrumentKey** | utility::string_t | Instrument key for an underlying symbol | [required]
**expiryDate** | boost::optional&lt;utility::string_t&gt; | Expiry date in format: YYYY-mm-dd | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[GetOptionContractResponse](GetOptionContractResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getPutCallOptionChain

> std::shared_ptr&lt;GetOptionChainResponse&gt; getPutCallOptionChain(instrumentKey, expiryDate)

Get option chain

This API provides the functionality to retrieve the option chain

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/OptionsApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    OptionsApi api(client);
    utility::string_t instrumentKey = utility::conversions::to_string_t("instrumentKey_example");
    utility::string_t expiryDate = utility::conversions::to_string_t("expiryDate_example");

    // Get option chain
    try {
        auto response = api.getPutCallOptionChain(instrumentKey, expiryDate).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling OptionsApi->getPutCallOptionChain: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**instrumentKey** | utility::string_t | Instrument key for an underlying symbol | [required]
**expiryDate** | utility::string_t | Expiry date in format: YYYY-mm-dd | [required]

### Return type

std::shared_ptr&lt;[GetOptionChainResponse](GetOptionChainResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)
