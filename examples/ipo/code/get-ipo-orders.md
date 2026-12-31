## Get IPO orders

Lists your IPO applications.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/IPOApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    auto client = upstox::client("{your_access_token}");
    IPOApi api(client);

    try {
        auto response = api.getIpoOrders(boost::none, boost::none).get();
        std::cout << upstox::serializeJson(response->toJson()) << std::endl;
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling IPOApi->getIpoOrders: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get IPO orders with pagination

Lists the first page of 20 IPO applications and prints the page metadata.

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
        auto response = api.getIpoOrders(to_string_t("1"), to_string_t("20")).get();
        std::cout << upstox::serializeJson(response->toJson()) << std::endl;
        if (response->metaDataIsSet() && response->getMetaData()->pageIsSet()) {
            auto page = response->getMetaData()->getPage();
            std::cout << "page: " << page->getPageNumber() << " of " << page->getTotalPages() << ", " << page->getRecords()
                      << " records of " << page->getTotalRecords() << std::endl;
        }
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling IPOApi->getIpoOrders: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Iterate over IPO orders and their bids

Prints each IPO order with its bids.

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
        auto response = api.getIpoOrders(to_string_t("1"), to_string_t("30")).get();
        for (const auto& order : response->getData()) {
            std::cout << to_utf8string(order->getOrderId()) << " " << to_utf8string(order->getSymbol()) << " "
                      << to_utf8string(order->getOrderStatus()) << " " << to_utf8string(order->getPaymentStatus()) << std::endl;
            for (const auto& bid : order->getBids()) {
                std::cout << "   bid: " << bid->getQuantity() << " @ " << bid->getPrice() << " = " << bid->getAmount() << std::endl;
            }
        }
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling IPOApi->getIpoOrders: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```
