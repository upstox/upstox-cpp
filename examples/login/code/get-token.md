## Get access token using auth code

Exchanges the authorization code from the login redirect for an access token.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/LoginApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    LoginApi api(client);

    try {
        auto response = api.token(
            to_string_t("{your_auth_code}"),
            to_string_t("{your_client_id}"),
            to_string_t("{your_client_secret}"),
            to_string_t("{your_redirect_url}"),
            to_string_t("authorization_code"),
            boost::none
        ).get();
        std::cout << upstox::serializeJson(response->toJson()) << std::endl;
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling LoginApi->token: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```
