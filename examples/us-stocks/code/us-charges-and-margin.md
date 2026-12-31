## Estimate charges for a market order

Charge estimate for buying 1 AAPL share at market.

```cpp
#include <iostream>
#include <iterator>
#include <memory>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/USStocksOrderApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    USStocksOrderApi api(client);

    // Nothing is placed
    auto body = std::make_shared<UsOrderEstimateRequest>();
    body->setQuantity(1);
    body->setInstrumentKey(to_string_t("US_EQ|AAPL"));
    body->setTransactionType(to_string_t("BUY"));
    body->setOrderType(to_string_t("MARKET"));

    try {
        auto response = api.estimateUsOrder(body).get();
        if (!response->dataIsSet()) {
            std::cout << "no data returned" << std::endl;
        } else {
            std::cout << "total charges: " << response->getData()->getTotalCharges() << std::endl;
            std::cout << "estimated total: " << response->getData()->getEstimatedTotal() << std::endl;
        }
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling USStocksOrderApi->estimateUsOrder: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Estimate charges for a limit order

Charge estimate for selling 0.5 AAPL shares at 150 USD.

```cpp
#include <iostream>
#include <iterator>
#include <memory>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/USStocksOrderApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    USStocksOrderApi api(client);

    auto body = std::make_shared<UsOrderEstimateRequest>();
    body->setQuantity(0.5);
    body->setPrice(150.0);
    body->setInstrumentKey(to_string_t("US_EQ|AAPL"));
    body->setTransactionType(to_string_t("SELL"));
    body->setOrderType(to_string_t("LIMIT"));

    try {
        auto response = api.estimateUsOrder(body).get();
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
        std::cerr << "Exception when calling USStocksOrderApi->estimateUsOrder: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Calculate margin for multiple orders

Total margin required for a basket of US orders.

```cpp
#include <iostream>
#include <iterator>
#include <memory>
#include <string>
#include <vector>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/USStocksChargesApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    USStocksChargesApi api(client);

    // Up to 20 orders; nothing is placed
    std::vector<std::shared_ptr<UsOrderEstimateRequest>> instruments;
    auto instrument1 = std::make_shared<UsOrderEstimateRequest>();
    instrument1->setQuantity(1);
    instrument1->setInstrumentKey(to_string_t("US_EQ|AAPL"));
    instrument1->setTransactionType(to_string_t("BUY"));
    instrument1->setOrderType(to_string_t("MARKET"));
    instruments.push_back(instrument1);
    auto instrument2 = std::make_shared<UsOrderEstimateRequest>();
    instrument2->setQuantity(2);
    instrument2->setPrice(100.0);
    instrument2->setInstrumentKey(to_string_t("US_EQ|MSFT"));
    instrument2->setTransactionType(to_string_t("BUY"));
    instrument2->setOrderType(to_string_t("LIMIT"));
    instruments.push_back(instrument2);
    auto body = std::make_shared<UsMarginRequest>();
    body->setInstruments(instruments);

    try {
        auto response = api.calculateUsMargin(body).get();
        if (!response->dataIsSet()) {
            std::cout << "no data returned" << std::endl;
        } else {
            auto data = response->getData();
            std::cout << "required margin: " << data->getRequiredMargin() << std::endl;
            std::cout << "sufficient: " << (data->isSufficient() ? "true" : "false") << " shortfall: " << data->getShortfall() << std::endl;
        }
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling USStocksChargesApi->calculateUsMargin: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```
