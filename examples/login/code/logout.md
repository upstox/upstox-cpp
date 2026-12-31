## Logout Request

Invalidates the current access token.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/LoginApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    auto client = upstox::client("{your_access_token}");
    LoginApi api(client);

    try {
        auto response = api.logout().get();
        std::cout << "logged out: " << (response->isData() ? "true" : "false") << std::endl;
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling LoginApi->logout: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```
