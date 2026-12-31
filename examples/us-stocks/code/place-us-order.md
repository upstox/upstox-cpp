## Place a market order by quantity

Buys 1.5 shares of AAPL at market.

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
using utility::conversions::to_utf8string;

int main() {
    auto client = upstox::client("{your_access_token}");
    USStocksOrderApi api(client);

    // Fractional quantities are allowed only on fractionable stocks
    auto body = std::make_shared<UsPlaceOrderRequest>();
    body->setQuantity(1.5);
    body->setValidity(to_string_t("DAY"));
    body->setInstrumentKey(to_string_t("US_EQ|AAPL"));
    body->setTransactionType(to_string_t("BUY"));
    body->setOrderType(to_string_t("MARKET"));

    try {
        auto response = api.placeUsOrder(body).get();
        if (!response->dataIsSet()) {
            std::cout << "no data returned" << std::endl;
        } else {
            std::cout << "order id: " << to_utf8string(response->getData()->getOrderId()) << std::endl;
        }
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling USStocksOrderApi->placeUsOrder: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Place a market order by USD amount

Buys 50 USD worth of AAPL at market.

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
using utility::conversions::to_utf8string;

int main() {
    auto client = upstox::client("{your_access_token}");
    USStocksOrderApi api(client);

    // Size the order by USD amount instead of quantity
    auto body = std::make_shared<UsPlaceOrderRequest>();
    body->setAmount(50.0);
    body->setValidity(to_string_t("DAY"));
    body->setInstrumentKey(to_string_t("US_EQ|AAPL"));
    body->setTransactionType(to_string_t("BUY"));
    body->setOrderType(to_string_t("MARKET"));

    try {
        auto response = api.placeUsOrder(body).get();
        if (!response->dataIsSet()) {
            std::cout << "no data returned" << std::endl;
        } else {
            std::cout << "order id: " << to_utf8string(response->getData()->getOrderId()) << std::endl;
        }
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling USStocksOrderApi->placeUsOrder: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Place a limit order

Buys 2 shares of AAPL with a limit price of 150.25 USD.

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
using utility::conversions::to_utf8string;

int main() {
    auto client = upstox::client("{your_access_token}");
    USStocksOrderApi api(client);

    auto body = std::make_shared<UsPlaceOrderRequest>();
    body->setQuantity(2);
    body->setPrice(150.25);
    body->setValidity(to_string_t("DAY"));
    body->setTag(to_string_t("my-us-order"));
    body->setInstrumentKey(to_string_t("US_EQ|AAPL"));
    body->setTransactionType(to_string_t("BUY"));
    body->setOrderType(to_string_t("LIMIT"));

    try {
        auto response = api.placeUsOrder(body).get();
        if (!response->dataIsSet()) {
            std::cout << "no data returned" << std::endl;
        } else {
            std::cout << "order id: " << to_utf8string(response->getData()->getOrderId()) << std::endl;
        }
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling USStocksOrderApi->placeUsOrder: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```
