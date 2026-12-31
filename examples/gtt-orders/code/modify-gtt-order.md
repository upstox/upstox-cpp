## Modify Single Leg GTT Order

Changes the entry trigger and quantity of a single-leg GTT order.

```cpp
#include <iostream>
#include <iterator>
#include <memory>
#include <string>
#include <vector>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/OrderV3Api.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    OrderV3Api api(client);

    std::vector<std::shared_ptr<GttRule>> rules;
    auto rule = std::make_shared<GttRule>();
    rule->setStrategy(to_string_t("ENTRY"));
    rule->setTriggerType(to_string_t("ABOVE"));
    rule->setTriggerPrice(7.3);
    rules.push_back(rule);
    auto body = std::make_shared<GttModifyOrderRequest>();
    body->setType(to_string_t("SINGLE"));
    body->setQuantity(1);
    body->setRules(rules);
    body->setGttOrderId(to_string_t("GTT-C25270200137952"));

    try {
        auto response = api.modifyGTTOrder(body, boost::none, boost::none).get();
        if (!response->dataIsSet()) {
            std::cout << "no data returned" << std::endl;
        } else {
            std::cout << "GTT order response:" << std::endl;
            std::cout << upstox::serializeJson(response->toJson()) << std::endl;
        }
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling OrderV3Api->modifyGTTOrder: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Modify Multiple Leg GTT Order

Changes the entry, target and stop-loss legs of a multi-leg GTT order.

```cpp
#include <iostream>
#include <iterator>
#include <memory>
#include <string>
#include <vector>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/OrderV3Api.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    OrderV3Api api(client);

    std::vector<std::shared_ptr<GttRule>> rules;
    auto rule1 = std::make_shared<GttRule>();
    rule1->setStrategy(to_string_t("ENTRY"));
    rule1->setTriggerType(to_string_t("ABOVE"));
    rule1->setTriggerPrice(7.3);
    rules.push_back(rule1);
    auto rule2 = std::make_shared<GttRule>();
    rule2->setStrategy(to_string_t("TARGET"));
    rule2->setTriggerType(to_string_t("IMMEDIATE"));
    rule2->setTriggerPrice(7.64);
    rules.push_back(rule2);
    auto rule3 = std::make_shared<GttRule>();
    rule3->setStrategy(to_string_t("STOPLOSS"));
    rule3->setTriggerType(to_string_t("IMMEDIATE"));
    rule3->setTriggerPrice(7.1);
    rules.push_back(rule3);
    auto body = std::make_shared<GttModifyOrderRequest>();
    body->setType(to_string_t("MULTIPLE"));
    body->setQuantity(1);
    body->setRules(rules);
    body->setGttOrderId(to_string_t("GTT-C25280200137522"));

    try {
        auto response = api.modifyGTTOrder(body, boost::none, boost::none).get();
        if (!response->dataIsSet()) {
            std::cout << "no data returned" << std::endl;
        } else {
            std::cout << "GTT order response:" << std::endl;
            std::cout << upstox::serializeJson(response->toJson()) << std::endl;
        }
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling OrderV3Api->modifyGTTOrder: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```
