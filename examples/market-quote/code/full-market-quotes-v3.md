## Get full market quote

Full quote (OHLC, depth, OI, circuit limits) for one instrument.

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
        auto response = api.getFullMarketQuoteV3(to_string_t("NSE_EQ|INE848E01016")).get();
        std::cout << upstox::serializeJson(response->toJson()) << std::endl;
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling MarketQuoteV3Api->getFullMarketQuoteV3: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get full market quote for multiple instrument keys

Pass a comma-separated list of instrument keys.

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

    // For multiple instruments (up to 500 in one call)
    try {
        auto response = api.getFullMarketQuoteV3(to_string_t("NSE_EQ|INE848E01016,NSE_EQ|INE669E01016")).get();
        std::cout << upstox::serializeJson(response->toJson()) << std::endl;
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling MarketQuoteV3Api->getFullMarketQuoteV3: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Read fields from the full market quote response

Walks the quote map and prints the main fields, OHLC and market depth.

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
using utility::conversions::to_utf8string;

int main() {
    auto client = upstox::client("{your_access_token}");
    MarketQuoteV3Api api(client);

    try {
        auto response = api.getFullMarketQuoteV3(to_string_t("NSE_EQ|INE848E01016")).get();
        // data is a map keyed by "<exchange>:<trading_symbol>"
        for (const auto& entry : response->getData()) {
            const auto& quote = entry.second;
            std::cout << to_utf8string(entry.first) << std::endl;
            std::cout << "  symbol                : " << to_utf8string(quote->getSymbol()) << std::endl;
            std::cout << "  instrument_token      : " << to_utf8string(quote->getInstrumentToken()) << std::endl;
            std::cout << "  last_price            : " << quote->getLastPrice() << std::endl;
            std::cout << "  volume                : " << quote->getVolume() << std::endl;
            std::cout << "  average_price         : " << quote->getAveragePrice() << std::endl;
            std::cout << "  net_change            : " << quote->getNetChange() << std::endl;
            std::cout << "  prev_close_price      : " << quote->getPrevClosePrice() << std::endl;
            std::cout << "  lower_circuit_limit   : " << quote->getLowerCircuitLimit() << std::endl;
            std::cout << "  upper_circuit_limit   : " << quote->getUpperCircuitLimit() << std::endl;
            std::cout << "  year_high / year_low  : " << quote->getYearHigh() << " / " << quote->getYearLow() << std::endl;
            std::cout << "  oi / previous_oi      : " << quote->getOi() << " / " << quote->getPreviousOi() << std::endl;
            std::cout << "  cas_eligible          : " << (quote->isCasEligible() ? "true" : "false") << std::endl;
            // Nested OHLC snapshot
            if (quote->ohlcIsSet()) {
                auto ohlc = quote->getOhlc();
                std::cout << "  ohlc                  : " << ohlc->getOpen() << " " << ohlc->getHigh() << " " << ohlc->getLow() << " "
                          << ohlc->getClose() << std::endl;
            }
            // Nested market depth (top 5 bids and asks)
            if (quote->depthIsSet()) {
                for (const auto& bid : quote->getDepth()->getBuy()) {
                    std::cout << "  bid: " << bid->getPrice() << " " << bid->getQuantity() << " " << bid->getOrders() << std::endl;
                }
                for (const auto& ask : quote->getDepth()->getSell()) {
                    std::cout << "  ask: " << ask->getPrice() << " " << ask->getQuantity() << " " << ask->getOrders() << std::endl;
                }
            }
        }
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling MarketQuoteV3Api->getFullMarketQuoteV3: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```
