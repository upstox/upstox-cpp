## Get US order book

Lists today's US orders in every state.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/USStocksOrderApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_utf8string;

int main() {
    auto client = upstox::client("{your_access_token}");
    USStocksOrderApi api(client);

    // Today's orders in every state
    try {
        auto response = api.getUsOrderBook(boost::none).get();
        for (const auto& order : response->getData()) {
            std::cout << to_utf8string(order->getOrderId()) << " " << to_utf8string(order->getTradingSymbol()) << " "
                      << to_utf8string(order->getStatus()) << " " << order->getFilledQuantity() << std::endl;
        }
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling USStocksOrderApi->getUsOrderBook: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get US order book filtered by tag

Lists today's US orders placed with a given tag.

```cpp
#include <iostream>
#include <iterator>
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

    // Exact, case-sensitive match on the tag set when placing the order
    try {
        auto response = api.getUsOrderBook(to_string_t("my-us-order")).get();
        for (const auto& order : response->getData()) {
            std::cout << to_utf8string(order->getOrderId()) << " " << to_utf8string(order->getTag()) << " " << to_utf8string(order->getStatus())
                      << std::endl;
        }
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling USStocksOrderApi->getUsOrderBook: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get US order details by order id

Fetches the status of one US order.

```cpp
#include <iostream>
#include <iterator>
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

    try {
        auto response = api.getUsOrderDetails(to_string_t("{us_order_id}")).get();
        if (!response->dataIsSet()) {
            std::cout << "no data returned" << std::endl;
        } else {
            std::cout << to_utf8string(response->getData()->getStatus()) << " " << to_utf8string(response->getData()->getStatusMessage()) << std::endl;
        }
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling USStocksOrderApi->getUsOrderDetails: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```
