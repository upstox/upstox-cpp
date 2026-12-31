# upstox_client::api::UserApi

All URIs are relative to *https://api.upstox.com*

Method | HTTP request | Description
------------- | ------------- | -------------
[**cancelPayout**](UserApi.md#cancelpayout) | **DELETE** /v2/user/payments/payout/{transaction_id} | 
[**getKillSwitch**](UserApi.md#getkillswitch) | **GET** /v2/user/kill-switch | Get kill switch status
[**getPayinHistory**](UserApi.md#getpayinhistory) | **GET** /v2/user/payments/payin | 
[**getPayoutHistory**](UserApi.md#getpayouthistory) | **GET** /v2/user/payments/payout | 
[**getPayoutModes**](UserApi.md#getpayoutmodes) | **GET** /v2/user/payments/payout/modes | 
[**getProfile**](UserApi.md#getprofile) | **GET** /v2/user/profile | Get profile
[**getUserFundMargin**](UserApi.md#getuserfundmargin) | **GET** /v2/user/get-funds-and-margin | Get User Fund And Margin
[**getUserFundMarginV3**](UserApi.md#getuserfundmarginv3) | **GET** /v3/user/get-funds-and-margin | Get User Fund And Margin
[**getUserIps**](UserApi.md#getuserips) | **GET** /v2/user/ip | 
[**initiatePayout**](UserApi.md#initiatepayout) | **POST** /v2/user/payments/payout | 
[**modifyPayout**](UserApi.md#modifypayout) | **PUT** /v2/user/payments/payout/{transaction_id} | 
[**updateKillSwitch**](UserApi.md#updatekillswitch) | **POST** /v2/user/kill-switch | Update kill switch
[**updateUserIp**](UserApi.md#updateuserip) | **PUT** /v2/user/ip | 


## cancelPayout

> std::shared_ptr&lt;PayoutDetailsResponse&gt; cancelPayout(transactionId)

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/UserApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    UserApi api(client);
    utility::string_t transactionId = utility::conversions::to_string_t("transactionId_example");

    // cancelPayout
    try {
        auto response = api.cancelPayout(transactionId).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling UserApi->cancelPayout: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**transactionId** | utility::string_t | Payout transaction id | [required]

### Return type

std::shared_ptr&lt;[PayoutDetailsResponse](PayoutDetailsResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getKillSwitch

> std::shared_ptr&lt;KillSwitchResponse&gt; getKillSwitch()

Get kill switch status

Returns the disable/enable status of all trading segments for the user.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/UserApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    UserApi api(client);

    // Get kill switch status
    try {
        auto response = api.getKillSwitch().get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling UserApi->getKillSwitch: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

This endpoint does not need any parameter.

### Return type

std::shared_ptr&lt;[KillSwitchResponse](KillSwitchResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getPayinHistory

> std::shared_ptr&lt;PaymentHistoryResponse&gt; getPayinHistory()

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/UserApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    UserApi api(client);

    // getPayinHistory
    try {
        auto response = api.getPayinHistory().get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling UserApi->getPayinHistory: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

This endpoint does not need any parameter.

### Return type

std::shared_ptr&lt;[PaymentHistoryResponse](PaymentHistoryResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getPayoutHistory

> std::shared_ptr&lt;PaymentHistoryResponse&gt; getPayoutHistory()

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/UserApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    UserApi api(client);

    // getPayoutHistory
    try {
        auto response = api.getPayoutHistory().get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling UserApi->getPayoutHistory: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

This endpoint does not need any parameter.

### Return type

std::shared_ptr&lt;[PaymentHistoryResponse](PaymentHistoryResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getPayoutModes

> std::shared_ptr&lt;PayoutModesResponse&gt; getPayoutModes()

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/UserApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    UserApi api(client);

    // getPayoutModes
    try {
        auto response = api.getPayoutModes().get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling UserApi->getPayoutModes: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

This endpoint does not need any parameter.

### Return type

std::shared_ptr&lt;[PayoutModesResponse](PayoutModesResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getProfile

> std::shared_ptr&lt;GetProfileResponse&gt; getProfile()

Get profile

This API allows to fetch the complete information of the user who is logged in including the products, order types and exchanges enabled for the user

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/UserApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    UserApi api(client);

    // Get profile
    try {
        auto response = api.getProfile().get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling UserApi->getProfile: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

This endpoint does not need any parameter.

### Return type

std::shared_ptr&lt;[GetProfileResponse](GetProfileResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getUserFundMargin

> std::shared_ptr&lt;GetUserFundMarginResponse&gt; getUserFundMargin(segment)

Get User Fund And Margin

Shows the balance of the user in equity and commodity market.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/UserApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    UserApi api(client);
    boost::optional<utility::string_t> segment = utility::conversions::to_string_t("segment_example");

    // Get User Fund And Margin
    try {
        auto response = api.getUserFundMargin(segment).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling UserApi->getUserFundMargin: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**segment** | boost::optional&lt;utility::string_t&gt; |  | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[GetUserFundMarginResponse](GetUserFundMarginResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getUserFundMarginV3

> std::shared_ptr&lt;GetUserFundMarginV3Response&gt; getUserFundMarginV3()

Get User Fund And Margin

Shows the detailed balance breakdown of the user including cash, pledged margin, available-to-trade, and unavailable-to-trade components.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/UserApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    UserApi api(client);

    // Get User Fund And Margin
    try {
        auto response = api.getUserFundMarginV3().get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling UserApi->getUserFundMarginV3: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

This endpoint does not need any parameter.

### Return type

std::shared_ptr&lt;[GetUserFundMarginV3Response](GetUserFundMarginV3Response.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## getUserIps

> std::shared_ptr&lt;UserIpResponse&gt; getUserIps()

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/UserApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    UserApi api(client);

    // getUserIps
    try {
        auto response = api.getUserIps().get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling UserApi->getUserIps: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

This endpoint does not need any parameter.

### Return type

std::shared_ptr&lt;[UserIpResponse](UserIpResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## initiatePayout

> std::shared_ptr&lt;PayoutDetailsResponse&gt; initiatePayout(initiatePayoutRequest)

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/UserApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    UserApi api(client);
    std::shared_ptr<InitiatePayoutRequest> initiatePayoutRequest = std::make_shared<InitiatePayoutRequest>();

    // initiatePayout
    try {
        auto response = api.initiatePayout(initiatePayoutRequest).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling UserApi->initiatePayout: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**initiatePayoutRequest** | std::shared_ptr&lt;[InitiatePayoutRequest](InitiatePayoutRequest.md)&gt; |  | [required]

### Return type

std::shared_ptr&lt;[PayoutDetailsResponse](PayoutDetailsResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## modifyPayout

> std::shared_ptr&lt;PayoutDetailsResponse&gt; modifyPayout(transactionId, modifyPayoutRequest)

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/UserApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    UserApi api(client);
    utility::string_t transactionId = utility::conversions::to_string_t("transactionId_example");
    std::shared_ptr<ModifyPayoutRequest> modifyPayoutRequest = std::make_shared<ModifyPayoutRequest>();

    // modifyPayout
    try {
        auto response = api.modifyPayout(transactionId, modifyPayoutRequest).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling UserApi->modifyPayout: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**transactionId** | utility::string_t | Payout transaction id | [required]
**modifyPayoutRequest** | std::shared_ptr&lt;[ModifyPayoutRequest](ModifyPayoutRequest.md)&gt; |  | [required]

### Return type

std::shared_ptr&lt;[PayoutDetailsResponse](PayoutDetailsResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## updateKillSwitch

> std::shared_ptr&lt;KillSwitchResponse&gt; updateKillSwitch(killSwitchSegmentUpdateRequest)

Update kill switch

Enable or disable specific trading segments.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/UserApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    UserApi api(client);
    std::vector<std::shared_ptr<KillSwitchSegmentUpdateRequest>> killSwitchSegmentUpdateRequest = {std::make_shared<KillSwitchSegmentUpdateRequest>()};

    // Update kill switch
    try {
        auto response = api.updateKillSwitch(killSwitchSegmentUpdateRequest).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling UserApi->updateKillSwitch: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**killSwitchSegmentUpdateRequest** | std::vector&lt;std::shared_ptr&lt;[KillSwitchSegmentUpdateRequest](KillSwitchSegmentUpdateRequest.md)&gt;&gt; |  | [required]

### Return type

std::shared_ptr&lt;[KillSwitchResponse](KillSwitchResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## updateUserIp

> std::shared_ptr&lt;UserIpResponse&gt; updateUserIp(updateUserIpRequest)

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/UserApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    UserApi api(client);
    std::shared_ptr<UpdateUserIpRequest> updateUserIpRequest = std::make_shared<UpdateUserIpRequest>();

    // updateUserIp
    try {
        auto response = api.updateUserIp(updateUserIpRequest).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling UserApi->updateUserIp: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**updateUserIpRequest** | std::shared_ptr&lt;[UpdateUserIpRequest](UpdateUserIpRequest.md)&gt; |  | [required]

### Return type

std::shared_ptr&lt;[UserIpResponse](UserIpResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)
