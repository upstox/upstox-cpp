# upstox_client::api::InstrumentsApi

All URIs are relative to *https://api.upstox.com*

Method | HTTP request | Description
------------- | ------------- | -------------
[**searchInstrument**](InstrumentsApi.md#searchinstrument) | **GET** /v2/instruments/search | Search instruments


## searchInstrument

> std::shared_ptr&lt;SearchInstrumentResponse&gt; searchInstrument(query, exchanges, segments, instrumentTypes, expiry, atmOffset, pageNumber, records)

Search instruments

This API provides the functionality to retrieve the instrument details for searched query

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/InstrumentsApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    InstrumentsApi api(client);
    utility::string_t query = utility::conversions::to_string_t("query_example");
    boost::optional<utility::string_t> exchanges = utility::conversions::to_string_t("exchanges_example");
    boost::optional<utility::string_t> segments = utility::conversions::to_string_t("segments_example");
    boost::optional<utility::string_t> instrumentTypes = utility::conversions::to_string_t("instrumentTypes_example");
    boost::optional<utility::string_t> expiry = utility::conversions::to_string_t("expiry_example");
    boost::optional<int32_t> atmOffset = 56;
    boost::optional<int32_t> pageNumber = 56;
    boost::optional<int32_t> records = 56;

    // Search instruments
    try {
        auto response = api.searchInstrument(query, exchanges, segments, instrumentTypes, expiry, atmOffset, pageNumber, records).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling InstrumentsApi->searchInstrument: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**query** | utility::string_t | natural language query | [required]
**exchanges** | boost::optional&lt;utility::string_t&gt; | Comma separated exchanges | [optional] pass `boost::none` to omit
**segments** | boost::optional&lt;utility::string_t&gt; | Comma separated segments | [optional] pass `boost::none` to omit
**instrumentTypes** | boost::optional&lt;utility::string_t&gt; | Comma separated instrument types | [optional] pass `boost::none` to omit
**expiry** | boost::optional&lt;utility::string_t&gt; | expiry in format: yyyy-MM-dd | [optional] pass `boost::none` to omit
**atmOffset** | boost::optional&lt;int32_t&gt; | page number greater than or equal to 1 | [optional] pass `boost::none` to omit
**pageNumber** | boost::optional&lt;int32_t&gt; | ATM offset number for queries like ATM, ATM+1, ATM-1, etc. | [optional] pass `boost::none` to omit
**records** | boost::optional&lt;int32_t&gt; | no of records in a single page | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[SearchInstrumentResponse](SearchInstrumentResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)
