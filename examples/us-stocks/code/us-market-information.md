## Get US market status

Current open/close status of the US market.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/USMarketHolidaysAndTimingsApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    auto client = upstox::client("{your_access_token}");
    USMarketHolidaysAndTimingsApi api(client);

    try {
        auto response = api.getUsMarketStatus().get();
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
        std::cerr << "Exception when calling USMarketHolidaysAndTimingsApi->getUsMarketStatus: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get US market holidays for the year

Lists all US market holidays of the current year.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/USMarketHolidaysAndTimingsApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_utf8string;

int main() {
    auto client = upstox::client("{your_access_token}");
    USMarketHolidaysAndTimingsApi api(client);

    try {
        auto response = api.getUsHolidays().get();
        for (const auto& holiday : response->getData()) {
            std::cout << to_utf8string(holiday->getDate()) << " " << to_utf8string(holiday->getHolidayType()) << std::endl;
        }
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling USMarketHolidaysAndTimingsApi->getUsHolidays: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get US market holiday on a date

Holiday details for one date.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/USMarketHolidaysAndTimingsApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    USMarketHolidaysAndTimingsApi api(client);

    // Empty list when the date is not a holiday
    try {
        auto response = api.getUsHoliday(to_string_t("2026-11-26")).get();
        std::cout << upstox::serializeJson(response->toJson()) << std::endl;
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling USMarketHolidaysAndTimingsApi->getUsHoliday: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get US market timings on a date

US trading sessions on one date.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/USMarketHolidaysAndTimingsApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    USMarketHolidaysAndTimingsApi api(client);

    // Regular and overnight sessions; empty list when the market is closed
    try {
        auto response = api.getUsExchangeTimings(to_string_t("2026-11-27")).get();
        std::cout << upstox::serializeJson(response->toJson()) << std::endl;
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling USMarketHolidaysAndTimingsApi->getUsExchangeTimings: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```
