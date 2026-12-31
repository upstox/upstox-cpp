# upstox_client::api::LoginApi

All URIs are relative to *https://api.upstox.com*

Method | HTTP request | Description
------------- | ------------- | -------------
[**authorize**](LoginApi.md#authorize) | **GET** /v2/login/authorization/dialog | Authorize API
[**generateTokenViaTotpAndPin**](LoginApi.md#generatetokenviatotpandpin) | **POST** /v2/totp-login/authorization/token | Generate token using TOTP and PIN
[**initTokenRequestForIndieUser**](LoginApi.md#inittokenrequestforindieuser) | **POST** /v3/login/auth/token/request/{client_id} | Init token API
[**logout**](LoginApi.md#logout) | **DELETE** /v2/logout | Logout
[**token**](LoginApi.md#token) | **POST** /v2/login/authorization/token | Get token API


## authorize

> void authorize(clientId, redirectUri, state, scope)

Authorize API

This provides details on the login endpoint.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/LoginApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // This call needs no access token
    auto client = upstox::client("");
    LoginApi api(client);
    utility::string_t clientId = utility::conversions::to_string_t("clientId_example");
    utility::string_t redirectUri = utility::conversions::to_string_t("redirectUri_example");
    boost::optional<utility::string_t> state = utility::conversions::to_string_t("state_example");
    boost::optional<utility::string_t> scope = utility::conversions::to_string_t("scope_example");

    // Authorize API
    try {
        api.authorize(clientId, redirectUri, state, scope).get();
        std::cout << "authorize succeeded" << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling LoginApi->authorize: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**clientId** | utility::string_t |  | [required]
**redirectUri** | utility::string_t |  | [required]
**state** | boost::optional&lt;utility::string_t&gt; |  | [optional] pass `boost::none` to omit
**scope** | boost::optional&lt;utility::string_t&gt; |  | [optional] pass `boost::none` to omit

### Return type

void

### Authorization

No authorization required

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## generateTokenViaTotpAndPin

> std::shared_ptr&lt;TokenResponse&gt; generateTokenViaTotpAndPin(xApiKey, totpPinTokenRequest, xUserId)

Generate token using TOTP and PIN

This API generates an access token for an automation client using the app's API key together with the user's 6-digit PIN and 6-digit TOTP

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/LoginApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // This call needs no access token
    auto client = upstox::client("");
    LoginApi api(client);
    utility::string_t xApiKey = utility::conversions::to_string_t("xApiKey_example");
    std::shared_ptr<TotpPinTokenRequest> totpPinTokenRequest = std::make_shared<TotpPinTokenRequest>();
    boost::optional<utility::string_t> xUserId = utility::conversions::to_string_t("xUserId_example");

    // Generate token using TOTP and PIN
    try {
        auto response = api.generateTokenViaTotpAndPin(xApiKey, totpPinTokenRequest, xUserId).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling LoginApi->generateTokenViaTotpAndPin: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**xApiKey** | utility::string_t | OAuth API key that identifies the app | [required]
**totpPinTokenRequest** | std::shared_ptr&lt;[TotpPinTokenRequest](TotpPinTokenRequest.md)&gt; |  | [required]
**xUserId** | boost::optional&lt;utility::string_t&gt; | User id to log in. Required for multi-client apps (6 alphanumeric characters); optional for individual apps, but must match the app's registered user when supplied | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[TokenResponse](TokenResponse.md)&gt;

### Authorization

No authorization required

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## initTokenRequestForIndieUser

> std::shared_ptr&lt;IndieUserInitTokenResponse&gt; initTokenRequestForIndieUser(clientId, indieUserTokenRequest)

Init token API

This API provides the initialize the generate token and it's expiry for an indie user

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/LoginApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // This call needs no access token
    auto client = upstox::client("");
    LoginApi api(client);
    utility::string_t clientId = utility::conversions::to_string_t("clientId_example");
    std::shared_ptr<IndieUserTokenRequest> indieUserTokenRequest = std::make_shared<IndieUserTokenRequest>();

    // Init token API
    try {
        auto response = api.initTokenRequestForIndieUser(clientId, indieUserTokenRequest).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling LoginApi->initTokenRequestForIndieUser: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**clientId** | utility::string_t |  | [required]
**indieUserTokenRequest** | std::shared_ptr&lt;[IndieUserTokenRequest](IndieUserTokenRequest.md)&gt; |  | [required]

### Return type

std::shared_ptr&lt;[IndieUserInitTokenResponse](IndieUserInitTokenResponse.md)&gt;

### Authorization

No authorization required

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## logout

> std::shared_ptr&lt;LogoutResponse&gt; logout()

Logout

Logout

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/LoginApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // Configure OAuth2 access token for authorization: OAUTH2
    auto client = upstox::client("YOUR_ACCESS_TOKEN");
    LoginApi api(client);

    // Logout
    try {
        auto response = api.logout().get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling LoginApi->logout: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

This endpoint does not need any parameter.

### Return type

std::shared_ptr&lt;[LogoutResponse](LogoutResponse.md)&gt;

### Authorization

OAUTH2

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)


## token

> std::shared_ptr&lt;TokenResponse&gt; token(code, clientId, clientSecret, redirectUri, grantType, refreshExtendedToken)

Get token API

This API provides the functionality to obtain opaque token from authorization_code exchange and also provides the user’s profile in the same response.

### Example

```cpp
#include <iostream>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/LoginApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    // This call needs no access token
    auto client = upstox::client("");
    LoginApi api(client);
    utility::string_t code = utility::conversions::to_string_t("code_example");
    utility::string_t clientId = utility::conversions::to_string_t("clientId_example");
    utility::string_t clientSecret = utility::conversions::to_string_t("clientSecret_example");
    utility::string_t redirectUri = utility::conversions::to_string_t("redirectUri_example");
    utility::string_t grantType = utility::conversions::to_string_t("grantType_example");
    boost::optional<bool> refreshExtendedToken = true;

    // Get token API
    try {
        auto response = api.token(code, clientId, clientSecret, redirectUri, grantType, refreshExtendedToken).get();
        std::cout << response->toJson().serialize() << std::endl;
    } catch (const ApiException& e) {
        std::cerr << "Exception when calling LoginApi->token: " << e.what() << std::endl;
        return 1;
    }
}
```

### Parameters

Name | Type | Description | Notes
------------- | ------------- | ------------- | -------------
**code** | utility::string_t |  | [required]
**clientId** | utility::string_t | OAuth API key that is a public identifier for app | [required]
**clientSecret** | utility::string_t | OAuth client secret that is a private secret known only to app and authorization server | [required]
**redirectUri** | utility::string_t | Authorization server will redirect the user back to the application via redirect url | [required]
**grantType** | utility::string_t | Type of grant used to get an access token | [required]
**refreshExtendedToken** | boost::optional&lt;bool&gt; | Whether to refresh (regenerate) the extended access token. Defaults to false when absent. Set to true to refresh; false or omit to reuse an existing extended token when available. | [optional] pass `boost::none` to omit

### Return type

std::shared_ptr&lt;[TokenResponse](TokenResponse.md)&gt;

### Authorization

No authorization required

[[Back to top]](#) [[Back to API list]](API_REFERENCE.md#documentation-for-api-endpoints) [[Back to Model list]](API_REFERENCE.md#documentation-for-models) [[Back to README]](../README.md)
