## Get report meta data for equity segment

Row count and page size of the equity P&L report.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/TradeProfitAndLossApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    TradeProfitAndLossApi api(client);

    // Financial year is the last 2 digits of both years, e.g. 2324 for 2023-24
    // Dates are dd-mm-yyyy and must fall inside the financial year
    try {
        auto response = api.getTradeWiseProfitAndLossMetaData(
            to_string_t("EQ"),
            to_string_t("2324"),
            to_string_t("02-04-2023"),
            to_string_t("20-03-2024")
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
        std::cerr << "Exception when calling TradeProfitAndLossApi->getTradeWiseProfitAndLossMetaData: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```
