## Get payout history

Lists withdrawals from your trading account.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/UserApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    auto client = upstox::client("{your_access_token}");
    UserApi api(client);

    try {
        auto response = api.getPayoutHistory().get();
        std::cout << upstox::serializeJson(response->toJson()) << std::endl;
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling UserApi->getPayoutHistory: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get payout modes

Lists the payout modes available to you.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/UserApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    auto client = upstox::client("{your_access_token}");
    UserApi api(client);

    try {
        auto response = api.getPayoutModes().get();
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
        std::cerr << "Exception when calling UserApi->getPayoutModes: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Initiate payout

Requests a withdrawal of 1000 via IMPS (moves real funds).

```cpp
#include <iostream>
#include <iterator>
#include <memory>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/UserApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    UserApi api(client);

    // mode is one of the values returned by UserApi::getPayoutModes (e.g. IMPS)
    auto body = std::make_shared<InitiatePayoutRequest>();
    body->setMode(to_string_t("IMPS"));
    body->setAmount(1000.0);

    try {
        auto response = api.initiatePayout(body).get();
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
        std::cerr << "Exception when calling UserApi->initiatePayout: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Modify payout

Changes the amount of a pending withdrawal.

```cpp
#include <iostream>
#include <iterator>
#include <memory>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/UserApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    UserApi api(client);

    auto body = std::make_shared<ModifyPayoutRequest>();
    body->setAmount(2000.0);

    try {
        auto response = api.modifyPayout(to_string_t("{transaction_id}"), body).get();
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
        std::cerr << "Exception when calling UserApi->modifyPayout: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Cancel payout

Cancels a pending withdrawal.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/UserApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    UserApi api(client);

    try {
        auto response = api.cancelPayout(to_string_t("{transaction_id}")).get();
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
        std::cerr << "Exception when calling UserApi->cancelPayout: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```
