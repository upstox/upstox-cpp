## Modify a delivery order

Changes an open order to a MARKET order for 2 units through the V2 endpoint.

```cpp
#include <iostream>
#include <iterator>
#include <memory>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/OrderApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    OrderApi api(client);

    auto body = std::make_shared<ModifyOrderRequest>();
    body->setQuantity(2);
    body->setValidity(to_string_t("DAY"));
    body->setPrice(0);
    body->setOrderId(to_string_t("231222010275930"));
    body->setOrderType(to_string_t("MARKET"));
    body->setDisclosedQuantity(0);
    body->setTriggerPrice(0);

    try {
        auto response = api.modifyOrder(body, boost::none).get();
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
        std::cerr << "Exception when calling OrderApi->modifyOrder: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```
