## Get Historical Candle Data for Expired Instruments

Fetches 1-minute candles for an expired instrument key (`<segment>|<token>|<expiry>`).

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
        auto response = api.getExpiredHistoricalCandleData(
            to_string_t("NSE_FO|54452|24-04-2025"),
            to_string_t("1minute"),
            to_string_t("2025-04-24"),
            to_string_t("2025-04-24")
        ).get();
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
        std::cerr << "Exception when calling ExpiredInstrumentApi->getExpiredHistoricalCandleData: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```
