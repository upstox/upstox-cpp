# upstox_client::api::NewsApi

All URIs are relative to *https://api.upstox.com*

Method | HTTP request | Description
------------- | ------------- | -------------
[**getNews**](NewsApi.md#getnews) | **GET** /v2/news | Get News


## getNews

> std::shared_ptr&lt;GetNewsResponse&gt; getNews(category, instrumentKeys, pageNumber, pageSize)

Get News

Fetches news articles for the given instrument keys, or the user's current positions or holdings.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/NewsApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    NewsApi api(client);
    utility::string_t category = utility::conversions::to_string_t("category_example");
    boost::optional<utility::string_t> instrumentKeys = utility::conversions::to_string_t("instrumentKeys_example");
    boost::optional<int32_t> pageNumber = 56;
    boost::optional<int32_t> pageSize = 56;

    // Get News
    try {
        auto response = api.getNews(category, instrumentKeys, pageNumber, pageSize).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling NewsApi->getNews: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**category** | utility::string_t | Category of news to fetch. Allowed values: instrument_keys, positions, holdings | [required]
**instrumentKeys** | boost::optional&lt;utility::string_t&gt; | Comma-separated list of instrument keys. Required when category is instrument_keys. | [optional] pass `boost::none` to omit
**pageNumber** | boost::optional&lt;int32_t&gt; | Page number for pagination | [optional] pass `boost::none` to omit
**pageSize** | boost::optional&lt;int32_t&gt; | Number of records per page | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[GetNewsResponse](GetNewsResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)
