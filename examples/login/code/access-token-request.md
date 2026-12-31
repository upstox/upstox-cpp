## Access token request

Starts the access-token request flow for an individual (indie) user.

```cpp
#include <iostream>
#include <iterator>
#include <memory>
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

    auto body = std::make_shared<IndieUserTokenRequest>();
    body->setClientSecret(to_string_t("****"));

    try {
        auto response = api.initTokenRequestForIndieUser(to_string_t("*****"), body).get();
        if (!response->dataIsSet()) {
            std::cout << "no data returned" << std::endl;
        } else {
            std::cout << upstox::serializeJson(response->toJson()) << std::endl;
        }
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling LoginApi->initTokenRequestForIndieUser: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```
