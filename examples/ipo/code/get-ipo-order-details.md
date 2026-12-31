## Get IPO order details by order id

Fetches one IPO order.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/IPOApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    IPOApi api(client);

    // The order id comes from IPOApi::applyForIpo or IPOApi::getIpoOrders
    try {
        auto response = api.getIpoOrderById(to_string_t("{ipo_order_id}")).get();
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
        std::cerr << "Exception when calling IPOApi->getIpoOrderById: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Read the order and payment status of an IPO order

Prints the status fields and every bid of one IPO order.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/IPOApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;
using utility::conversions::to_utf8string;

int main() {
    auto client = upstox::client("{your_access_token}");
    IPOApi api(client);

    try {
        auto response = api.getIpoOrderById(to_string_t("{ipo_order_id}")).get();
        if (!response->dataIsSet()) {
            std::cout << "no data returned" << std::endl;
        } else {
            auto order = response->getData();
            std::cout << "symbol:          " << to_utf8string(order->getSymbol()) << std::endl;
            std::cout << "exchange:        " << to_utf8string(order->getExchange()) << std::endl;
            std::cout << "order status:    " << to_utf8string(order->getOrderStatus()) << std::endl;
            std::cout << "payment status:  " << to_utf8string(order->getPaymentStatus()) << std::endl;
            std::cout << "units allotted:  " << order->getUnitsAllotted() << std::endl;
            for (const auto& bid : order->getBids()) {
                std::cout << "   bid: " << bid->getQuantity() << " @ " << bid->getPrice() << " = " << bid->getAmount() << std::endl;
            }
        }
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling IPOApi->getIpoOrderById: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Look up the most recent IPO order

Reads the latest order id from the order list, then fetches its details.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/IPOApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    IPOApi api(client);

    try {
        auto orders = api.getIpoOrders(to_string_t("1"), to_string_t("1")).get();
        if (orders->getData().empty()) {
            std::cout << "no IPO orders found" << std::endl;
            return 0;
        }
        auto latest = orders->getData().front();
        auto response = api.getIpoOrderById(latest->getOrderId()).get();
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
        std::cerr << "Exception when calling IPOApi: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```
