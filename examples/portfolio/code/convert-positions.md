## Convert a position from intraday to delivery

Converts 1 unit of an intraday position to delivery.

```cpp
#include <iostream>
#include <iterator>
#include <memory>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/PortfolioApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    PortfolioApi api(client);

    auto body = std::make_shared<ConvertPositionRequest>();
    body->setInstrumentToken(to_string_t("NSE_EQ|INE528G01035"));
    body->setNewProduct(to_string_t("D"));
    body->setOldProduct(to_string_t("I"));
    body->setTransactionType(to_string_t("BUY"));
    body->setQuantity(1);

    try {
        auto response = api.convertPositions(body).get();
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
        std::cerr << "Exception when calling PortfolioApi->convertPositions: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Convert a position from delivery to intraday

Converts 1 unit of a delivery position to intraday.

```cpp
#include <iostream>
#include <iterator>
#include <memory>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/PortfolioApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    PortfolioApi api(client);

    auto body = std::make_shared<ConvertPositionRequest>();
    body->setInstrumentToken(to_string_t("NSE_EQ|INE528G01035"));
    body->setNewProduct(to_string_t("I"));
    body->setOldProduct(to_string_t("D"));
    body->setTransactionType(to_string_t("BUY"));
    body->setQuantity(1);

    try {
        auto response = api.convertPositions(body).get();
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
        std::cerr << "Exception when calling PortfolioApi->convertPositions: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```
