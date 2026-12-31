## Cancel an IPO order

Withdraws an IPO application by its order id.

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

    // The order id comes from IPOApi::applyForIpo or IPOApi::getIpoOrders
    try {
        auto response = api.cancelIpoOrder(to_string_t("{ipo_order_id}")).get();
        if (!response->dataIsSet()) {
            std::cout << "no data returned" << std::endl;
        } else {
            std::cout << "cancelled order id: " << to_utf8string(response->getData()->getOrderId()) << std::endl;
            std::cout << "status: " << to_utf8string(response->getData()->getStatus()) << std::endl;
        }
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling IPOApi->cancelIpoOrder: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Apply, then cancel the same IPO order

Applies for an IPO and immediately withdraws that application.

```cpp
#include <iostream>
#include <iterator>
#include <memory>
#include <string>
#include <vector>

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

    std::vector<std::shared_ptr<IpoBidRequest>> bids;
    auto bid = std::make_shared<IpoBidRequest>();
    bid->setQuantity(10);
    bid->setPrice(150.0);
    bids.push_back(bid);
    auto body = std::make_shared<IpoApplyRequest>();
    body->setId(to_string_t("{ipo_slug_id}"));
    body->setUpi(to_string_t("{your_upi_id}"));
    body->setCategory(to_string_t("IND"));
    body->setBids(bids);

    try {
        auto apply = api.applyForIpo(body).get();
        if (!apply->dataIsSet()) {
            std::cout << "no data returned" << std::endl;
            return 0;
        }
        utility::string_t orderId = apply->getData()->getOrderId();
        std::cout << "applied, order id: " << to_utf8string(orderId) << std::endl;

        auto cancel = api.cancelIpoOrder(orderId).get();
        if (cancel->dataIsSet()) {
            std::cout << "cancelled: " << to_utf8string(cancel->getData()->getStatus()) << std::endl;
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

> Note: cancellation is only accepted while the IPO bidding window is still
> open. Once the issue closes, the order can no longer be withdrawn — check
> `bidding_end_date` from `IPOApi::getIpoDetails` before cancelling.
