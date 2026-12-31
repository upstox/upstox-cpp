## Apply for an IPO

Submits a single-bid IPO application paid through a UPI mandate.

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
    // id is the IPO slug id returned by IPOApi::getIpoListing; category is IND or HNI; 1 to 3 bids
    auto body = std::make_shared<IpoApplyRequest>();
    body->setId(to_string_t("{ipo_slug_id}"));
    body->setUpi(to_string_t("{your_upi_id}"));
    body->setCategory(to_string_t("IND"));
    body->setBids(bids);

    try {
        auto response = api.applyForIpo(body).get();
        if (!response->dataIsSet()) {
            std::cout << "no data returned" << std::endl;
        } else {
            std::cout << "IPO order id: " << to_utf8string(response->getData()->getOrderId()) << std::endl;
        }
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling IPOApi->applyForIpo: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Apply for an IPO with multiple bids

Submits an HNI application with three bids at different prices.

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

int main() {
    auto client = upstox::client("{your_access_token}");
    IPOApi api(client);

    // Build valid bids from the cut-off price and lot size in IPOApi::getIpoDetails
    const int quantities[] = {10, 20, 30};
    const double prices[] = {150.0, 155.0, 160.0};
    std::vector<std::shared_ptr<IpoBidRequest>> bids;
    for (int i = 0; i < 3; i++) {
        auto bid = std::make_shared<IpoBidRequest>();
        bid->setQuantity(quantities[i]);
        bid->setPrice(prices[i]);
        bids.push_back(bid);
    }
    auto body = std::make_shared<IpoApplyRequest>();
    body->setId(to_string_t("{ipo_slug_id}"));
    body->setUpi(to_string_t("{your_upi_id}"));
    body->setCategory(to_string_t("HNI"));
    body->setBids(bids);

    try {
        auto response = api.applyForIpo(body).get();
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
        std::cerr << "Exception when calling IPOApi->applyForIpo: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

> Note: after a successful application, approve the UPI mandate request in your
> UPI app to block the funds. Until the mandate is approved, the order remains
> pending.
