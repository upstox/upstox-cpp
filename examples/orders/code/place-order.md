## Place a delivery market order

Delivery BUY at market price.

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

    auto body = std::make_shared<PlaceOrderRequest>();
    body->setQuantity(1);
    body->setProduct(to_string_t("D"));
    body->setValidity(to_string_t("DAY"));
    body->setPrice(0.0);
    body->setTag(to_string_t("string"));
    body->setInstrumentToken(to_string_t("NSE_EQ|INE528G01035"));
    body->setOrderType(to_string_t("MARKET"));
    body->setTransactionType(to_string_t("BUY"));
    body->setDisclosedQuantity(0);
    body->setTriggerPrice(0.0);
    body->setIsAmo(false);

    try {
        auto response = api.placeOrder(body, boost::none).get();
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
        std::cerr << "Exception when calling OrderApi->placeOrder: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Place a delivery limit order

Delivery BUY with a limit price of 20.0.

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

    auto body = std::make_shared<PlaceOrderRequest>();
    body->setQuantity(1);
    body->setProduct(to_string_t("D"));
    body->setValidity(to_string_t("DAY"));
    body->setPrice(20.0);
    body->setTag(to_string_t("string"));
    body->setInstrumentToken(to_string_t("NSE_EQ|INE528G01035"));
    body->setOrderType(to_string_t("LIMIT"));
    body->setTransactionType(to_string_t("BUY"));
    body->setDisclosedQuantity(0);
    body->setTriggerPrice(20.1);
    body->setIsAmo(false);

    try {
        auto response = api.placeOrder(body, boost::none).get();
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
        std::cerr << "Exception when calling OrderApi->placeOrder: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Place a delivery stop-loss order

Delivery stop-loss limit BUY triggered at 19.5.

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

    auto body = std::make_shared<PlaceOrderRequest>();
    body->setQuantity(1);
    body->setProduct(to_string_t("D"));
    body->setValidity(to_string_t("DAY"));
    body->setPrice(20);
    body->setTag(to_string_t("string"));
    body->setInstrumentToken(to_string_t("NSE_EQ|INE528G01035"));
    body->setOrderType(to_string_t("SL"));
    body->setTransactionType(to_string_t("BUY"));
    body->setDisclosedQuantity(0);
    body->setTriggerPrice(19.5);
    body->setIsAmo(false);

    try {
        auto response = api.placeOrder(body, boost::none).get();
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
        std::cerr << "Exception when calling OrderApi->placeOrder: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Place a delivery stop-loss order market

Delivery stop-loss market BUY triggered at 21.5.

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

    auto body = std::make_shared<PlaceOrderRequest>();
    body->setQuantity(1);
    body->setProduct(to_string_t("D"));
    body->setValidity(to_string_t("DAY"));
    body->setPrice(0.0);
    body->setTag(to_string_t("string"));
    body->setInstrumentToken(to_string_t("NSE_EQ|INE528G01035"));
    body->setOrderType(to_string_t("SL-M"));
    body->setTransactionType(to_string_t("BUY"));
    body->setDisclosedQuantity(0);
    body->setTriggerPrice(21.5);
    body->setIsAmo(false);

    try {
        auto response = api.placeOrder(body, boost::none).get();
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
        std::cerr << "Exception when calling OrderApi->placeOrder: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Place an intraday market order

Intraday BUY at market price.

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

    auto body = std::make_shared<PlaceOrderRequest>();
    body->setQuantity(1);
    body->setProduct(to_string_t("I"));
    body->setValidity(to_string_t("DAY"));
    body->setPrice(0.0);
    body->setTag(to_string_t("string"));
    body->setInstrumentToken(to_string_t("NSE_EQ|INE528G01035"));
    body->setOrderType(to_string_t("MARKET"));
    body->setTransactionType(to_string_t("BUY"));
    body->setDisclosedQuantity(0);
    body->setTriggerPrice(0.0);
    body->setIsAmo(false);

    try {
        auto response = api.placeOrder(body, boost::none).get();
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
        std::cerr << "Exception when calling OrderApi->placeOrder: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Place an intraday limit order

Intraday BUY with a limit price of 20.0.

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

    auto body = std::make_shared<PlaceOrderRequest>();
    body->setQuantity(1);
    body->setProduct(to_string_t("I"));
    body->setValidity(to_string_t("DAY"));
    body->setPrice(20.0);
    body->setTag(to_string_t("string"));
    body->setInstrumentToken(to_string_t("NSE_EQ|INE528G01035"));
    body->setOrderType(to_string_t("LIMIT"));
    body->setTransactionType(to_string_t("BUY"));
    body->setDisclosedQuantity(0);
    body->setTriggerPrice(20.1);
    body->setIsAmo(false);

    try {
        auto response = api.placeOrder(body, boost::none).get();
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
        std::cerr << "Exception when calling OrderApi->placeOrder: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Place an intraday stop-loss order

Intraday stop-loss limit BUY triggered at 19.5.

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

    auto body = std::make_shared<PlaceOrderRequest>();
    body->setQuantity(1);
    body->setProduct(to_string_t("I"));
    body->setValidity(to_string_t("DAY"));
    body->setPrice(20);
    body->setTag(to_string_t("string"));
    body->setInstrumentToken(to_string_t("NSE_EQ|INE528G01035"));
    body->setOrderType(to_string_t("SL"));
    body->setTransactionType(to_string_t("BUY"));
    body->setDisclosedQuantity(0);
    body->setTriggerPrice(19.5);
    body->setIsAmo(false);

    try {
        auto response = api.placeOrder(body, boost::none).get();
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
        std::cerr << "Exception when calling OrderApi->placeOrder: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Place an intraday stop-loss market order

Intraday stop-loss market BUY triggered at 21.5.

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

    auto body = std::make_shared<PlaceOrderRequest>();
    body->setQuantity(1);
    body->setProduct(to_string_t("I"));
    body->setValidity(to_string_t("DAY"));
    body->setPrice(0.0);
    body->setTag(to_string_t("string"));
    body->setInstrumentToken(to_string_t("NSE_EQ|INE528G01035"));
    body->setOrderType(to_string_t("SL-M"));
    body->setTransactionType(to_string_t("BUY"));
    body->setDisclosedQuantity(0);
    body->setTriggerPrice(21.5);
    body->setIsAmo(false);

    try {
        auto response = api.placeOrder(body, boost::none).get();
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
        std::cerr << "Exception when calling OrderApi->placeOrder: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Place a delivery market amo (after market order)

Delivery market BUY queued as an after-market order.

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

    auto body = std::make_shared<PlaceOrderRequest>();
    body->setQuantity(1);
    body->setProduct(to_string_t("D"));
    body->setValidity(to_string_t("DAY"));
    body->setPrice(0.0);
    body->setTag(to_string_t("string"));
    body->setInstrumentToken(to_string_t("NSE_EQ|INE528G01035"));
    body->setOrderType(to_string_t("MARKET"));
    body->setTransactionType(to_string_t("BUY"));
    body->setDisclosedQuantity(0);
    body->setTriggerPrice(0.0);
    body->setIsAmo(true);

    try {
        auto response = api.placeOrder(body, boost::none).get();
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
        std::cerr << "Exception when calling OrderApi->placeOrder: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```
