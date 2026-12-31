## Get trade history for equity segment

Past equity trades between 2025-04-01 and 2026-03-31, first page of 1000.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/PostTradeApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    PostTradeApi api(client);

    try {
        auto response = api.getTradesByDateRange(to_string_t("2025-04-01"), to_string_t("2026-03-31"), 1, 1000, to_string_t("EQ")).get();
        std::cout << upstox::serializeJson(response->toJson()) << std::endl;
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling PostTradeApi->getTradesByDateRange: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get trade history for futures and options segment

Past F&O trades between 2025-04-01 and 2026-03-31, first page of 1000.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/PostTradeApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    PostTradeApi api(client);

    try {
        auto response = api.getTradesByDateRange(to_string_t("2025-04-01"), to_string_t("2026-03-31"), 1, 1000, to_string_t("FO")).get();
        std::cout << upstox::serializeJson(response->toJson()) << std::endl;
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling PostTradeApi->getTradesByDateRange: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```
