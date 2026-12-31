## Get market status for a particular exchange

Current open/close status of NSE.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/MarketHolidaysAndTimingsApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    MarketHolidaysAndTimingsApi api(client);

    try {
        auto response = api.getMarketStatus(to_string_t("NSE")).get();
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
        std::cerr << "Exception when calling MarketHolidaysAndTimingsApi->getMarketStatus: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```
