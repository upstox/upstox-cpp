## Cancel an open order

Cancels an open US stock order.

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
        auto response = api.cancelUsOrder(to_string_t("{us_order_id}")).get();
        if (!response->dataIsSet()) {
            std::cout << "no data returned" << std::endl;
        } else {
            std::cout << "cancelled order id: " << to_utf8string(response->getData()->getOrderId()) << std::endl;
        }
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling USStocksOrderApi->cancelUsOrder: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```
