## Get ohlc (open, high, low, close) market quotes

Daily OHLC of one instrument.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/MarketQuoteV3Api.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    MarketQuoteV3Api api(client);

    // For a single instrument
    try {
        auto response = api.getMarketQuoteOHLC(to_string_t("1d"), to_string_t("NSE_EQ|INE669E01016")).get();
        std::cout << upstox::serializeJson(response->toJson()) << std::endl;
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling MarketQuoteV3Api->getMarketQuoteOHLC: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get ohlc (open, high, low, close) market quotes for multiple instrument keys

Daily OHLC for a comma-separated list of instruments.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/MarketQuoteV3Api.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    MarketQuoteV3Api api(client);

    // For multiple instruments
    try {
        auto response = api.getMarketQuoteOHLC(to_string_t("1d"), to_string_t("NSE_EQ|INE669E01016,NSE_EQ|INE848E01016")).get();
        std::cout << upstox::serializeJson(response->toJson()) << std::endl;
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling MarketQuoteV3Api->getMarketQuoteOHLC: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```
