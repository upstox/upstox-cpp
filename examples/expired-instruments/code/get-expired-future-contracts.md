## Get Expired Future Contracts for given instrument with expiry date

Lists the expired future contracts of Nifty 50 for one expiry date.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/ExpiredInstrumentApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    ExpiredInstrumentApi api(client);

    try {
        auto response = api.getExpiredFutureContracts(to_string_t("NSE_INDEX|Nifty 50"), to_string_t("2024-11-27")).get();
        std::cout << upstox::serializeJson(response->toJson()) << std::endl;
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling ExpiredInstrumentApi->getExpiredFutureContracts: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```
