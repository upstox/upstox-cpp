## Modify a delivery order

Changes an open order to a LIMIT at 9.12 through the V3 (HFT) endpoint.

```cpp
#include <iostream>
#include <iterator>
#include <memory>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/OrderV3Api.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    OrderV3Api api(client);

    auto body = std::make_shared<ModifyOrderRequest>();
    body->setQuantity(1);
    body->setValidity(to_string_t("DAY"));
    body->setPrice(9.12);
    body->setOrderId(to_string_t("25030310405859"));
    body->setOrderType(to_string_t("LIMIT"));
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
        std::cerr << "Exception when calling OrderV3Api->modifyOrder: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```
