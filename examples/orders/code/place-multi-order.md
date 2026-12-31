## Place a multi order

Places a single order through the multi-order endpoint.

```cpp
#include <iostream>
#include <iterator>
#include <memory>
#include <string>
#include <vector>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/OrderApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    OrderApi api(client);

    std::vector<std::shared_ptr<MultiOrderRequest>> orders;
    auto order = std::make_shared<MultiOrderRequest>();
    order->setQuantity(65);
    order->setProduct(to_string_t("D"));
    order->setValidity(to_string_t("DAY"));
    order->setPrice(0);
    order->setTag(to_string_t("string"));
    order->setSlice(false);
    order->setInstrumentToken(to_string_t("NSE_FO|53628"));
    order->setOrderType(to_string_t("MARKET"));
    order->setTransactionType(to_string_t("BUY"));
    order->setDisclosedQuantity(0);
    order->setTriggerPrice(0);
    order->setIsAmo(true);
    order->setCorrelationId(to_string_t("1"));
    orders.push_back(order);

    try {
        auto response = api.placeMultiOrder(orders, boost::none, boost::none).get();
        std::cout << upstox::serializeJson(response->toJson()) << std::endl;
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling OrderApi->placeMultiOrder: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Place Multiple BUY and SELL Orders

Places a BUY and a SELL leg in one request; each leg needs a unique correlation id.

```cpp
#include <iostream>
#include <iterator>
#include <memory>
#include <string>
#include <vector>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/OrderApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    OrderApi api(client);

    std::vector<std::shared_ptr<MultiOrderRequest>> orders;
    auto order1 = std::make_shared<MultiOrderRequest>();
    order1->setQuantity(65);
    order1->setProduct(to_string_t("D"));
    order1->setValidity(to_string_t("DAY"));
    order1->setPrice(0);
    order1->setTag(to_string_t("string"));
    order1->setSlice(false);
    order1->setInstrumentToken(to_string_t("NSE_FO|53628"));
    order1->setOrderType(to_string_t("MARKET"));
    order1->setTransactionType(to_string_t("BUY"));
    order1->setDisclosedQuantity(0);
    order1->setTriggerPrice(0);
    order1->setIsAmo(true);
    order1->setCorrelationId(to_string_t("1"));
    orders.push_back(order1);
    auto order2 = std::make_shared<MultiOrderRequest>();
    order2->setQuantity(65);
    order2->setProduct(to_string_t("D"));
    order2->setValidity(to_string_t("DAY"));
    order2->setPrice(0);
    order2->setTag(to_string_t("string"));
    order2->setSlice(false);
    order2->setInstrumentToken(to_string_t("NSE_FO|53630"));
    order2->setOrderType(to_string_t("MARKET"));
    order2->setTransactionType(to_string_t("SELL"));
    order2->setDisclosedQuantity(0);
    order2->setTriggerPrice(0);
    order2->setIsAmo(true);
    order2->setCorrelationId(to_string_t("2"));
    orders.push_back(order2);

    try {
        auto response = api.placeMultiOrder(orders, boost::none, boost::none).get();
        std::cout << upstox::serializeJson(response->toJson()) << std::endl;
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling OrderApi->placeMultiOrder: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Place Multiple Orders with Auto Slicing enabled

Lets the exchange freeze-quantity limit split the order automatically.

```cpp
#include <iostream>
#include <iterator>
#include <memory>
#include <string>
#include <vector>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/OrderApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    OrderApi api(client);

    std::vector<std::shared_ptr<MultiOrderRequest>> orders;
    auto order = std::make_shared<MultiOrderRequest>();
    order->setQuantity(3900);
    order->setProduct(to_string_t("D"));
    order->setValidity(to_string_t("DAY"));
    order->setPrice(0);
    order->setTag(to_string_t("string"));
    order->setSlice(true);
    order->setInstrumentToken(to_string_t("NSE_FO|53628"));
    order->setOrderType(to_string_t("MARKET"));
    order->setTransactionType(to_string_t("BUY"));
    order->setDisclosedQuantity(0);
    order->setTriggerPrice(0);
    order->setIsAmo(true);
    order->setCorrelationId(to_string_t("1"));
    orders.push_back(order);

    try {
        auto response = api.placeMultiOrder(orders, boost::none, boost::none).get();
        std::cout << upstox::serializeJson(response->toJson()) << std::endl;
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling OrderApi->placeMultiOrder: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```
