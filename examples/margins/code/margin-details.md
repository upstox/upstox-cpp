## Get margin details for equity delivery orders

Required margin for a delivery BUY of 5 shares of an equity instrument.

```cpp
#include <iostream>
#include <iterator>
#include <memory>
#include <string>
#include <vector>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/ChargeApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    ChargeApi api(client);

    std::vector<std::shared_ptr<Instrument>> instruments;
    auto instrument = std::make_shared<Instrument>();
    instrument->setInstrumentKey(to_string_t("NSE_EQ|INE528G01035"));
    instrument->setQuantity(5);
    instrument->setProduct(to_string_t("D"));
    instrument->setTransactionType(to_string_t("BUY"));
    instruments.push_back(instrument);
    auto body = std::make_shared<MarginRequest>();
    body->setInstruments(instruments);

    try {
        auto response = api.postMargin(body).get();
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
        std::cerr << "Exception when calling ChargeApi->postMargin: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get margin details for future delivery orders

Required margin for a delivery BUY of one lot (65 units) of a Nifty futures contract.

```cpp
#include <iostream>
#include <iterator>
#include <memory>
#include <string>
#include <vector>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/ChargeApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    ChargeApi api(client);

    std::vector<std::shared_ptr<Instrument>> instruments;
    auto instrument = std::make_shared<Instrument>();
    instrument->setInstrumentKey(to_string_t("NSE_FO|67118"));
    instrument->setQuantity(65);
    instrument->setProduct(to_string_t("D"));
    instrument->setTransactionType(to_string_t("BUY"));
    instruments.push_back(instrument);
    auto body = std::make_shared<MarginRequest>();
    body->setInstruments(instruments);

    try {
        auto response = api.postMargin(body).get();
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
        std::cerr << "Exception when calling ChargeApi->postMargin: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get margin details for option delivery orders

Required margin for a delivery BUY of one lot (65 units) of a Nifty option contract.

```cpp
#include <iostream>
#include <iterator>
#include <memory>
#include <string>
#include <vector>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/ChargeApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    ChargeApi api(client);

    std::vector<std::shared_ptr<Instrument>> instruments;
    auto instrument = std::make_shared<Instrument>();
    instrument->setInstrumentKey(to_string_t("NSE_FO|53628"));
    instrument->setQuantity(65);
    instrument->setProduct(to_string_t("D"));
    instrument->setTransactionType(to_string_t("BUY"));
    instruments.push_back(instrument);
    auto body = std::make_shared<MarginRequest>();
    body->setInstruments(instruments);

    try {
        auto response = api.postMargin(body).get();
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
        std::cerr << "Exception when calling ChargeApi->postMargin: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get margin details for MCX delivery orders

Required margin for a delivery BUY of 5 lots of a crude oil futures contract on MCX.

```cpp
#include <iostream>
#include <iterator>
#include <memory>
#include <string>
#include <vector>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/ChargeApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    ChargeApi api(client);

    std::vector<std::shared_ptr<Instrument>> instruments;
    auto instrument = std::make_shared<Instrument>();
    instrument->setInstrumentKey(to_string_t("MCX_FO|585909"));
    instrument->setQuantity(5);
    instrument->setProduct(to_string_t("D"));
    instrument->setTransactionType(to_string_t("BUY"));
    instruments.push_back(instrument);
    auto body = std::make_shared<MarginRequest>();
    body->setInstruments(instruments);

    try {
        auto response = api.postMargin(body).get();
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
        std::cerr << "Exception when calling ChargeApi->postMargin: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get margin details for currency delivery orders

Required margin for a delivery BUY of 5 lots of a USD-INR futures contract.

```cpp
#include <iostream>
#include <iterator>
#include <memory>
#include <string>
#include <vector>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/ChargeApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    ChargeApi api(client);

    std::vector<std::shared_ptr<Instrument>> instruments;
    auto instrument = std::make_shared<Instrument>();
    instrument->setInstrumentKey(to_string_t("NCD_FO|5282"));
    instrument->setQuantity(5);
    instrument->setProduct(to_string_t("D"));
    instrument->setTransactionType(to_string_t("BUY"));
    instruments.push_back(instrument);
    auto body = std::make_shared<MarginRequest>();
    body->setInstruments(instruments);

    try {
        auto response = api.postMargin(body).get();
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
        std::cerr << "Exception when calling ChargeApi->postMargin: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```
