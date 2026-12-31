## Get data with a 1-minute interval

Historical candles from 2025-01-01 to 2025-01-02 using unit `minutes` and interval `1`.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/HistoryV3Api.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    HistoryV3Api api(client);

    try {
        auto response = api.getHistoricalCandleDataRange(
            to_string_t("NSE_EQ|INE848E01016"),
            to_string_t("minutes"),
            1,
            to_string_t("2025-01-02"),
            to_string_t("2025-01-01")
        ).get();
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
        std::cerr << "Exception when calling HistoryV3Api->getHistoricalCandleDataRange: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get data with a 3-minute interval

Historical candles from 2025-01-01 to 2025-01-02 using unit `minutes` and interval `3`.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/HistoryV3Api.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    HistoryV3Api api(client);

    try {
        auto response = api.getHistoricalCandleDataRange(
            to_string_t("NSE_EQ|INE848E01016"),
            to_string_t("minutes"),
            3,
            to_string_t("2025-01-02"),
            to_string_t("2025-01-01")
        ).get();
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
        std::cerr << "Exception when calling HistoryV3Api->getHistoricalCandleDataRange: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get data with a 15-minute interval

Historical candles from 2025-01-01 to 2025-01-04 using unit `minutes` and interval `15`.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/HistoryV3Api.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    HistoryV3Api api(client);

    try {
        auto response = api.getHistoricalCandleDataRange(
            to_string_t("NSE_EQ|INE848E01016"),
            to_string_t("minutes"),
            15,
            to_string_t("2025-01-04"),
            to_string_t("2025-01-01")
        ).get();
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
        std::cerr << "Exception when calling HistoryV3Api->getHistoricalCandleDataRange: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get data with a 1-hour interval

Historical candles from 2025-01-01 to 2025-02-01 using unit `hours` and interval `1`.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/HistoryV3Api.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    HistoryV3Api api(client);

    try {
        auto response = api.getHistoricalCandleDataRange(
            to_string_t("NSE_EQ|INE848E01016"),
            to_string_t("hours"),
            1,
            to_string_t("2025-02-01"),
            to_string_t("2025-01-01")
        ).get();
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
        std::cerr << "Exception when calling HistoryV3Api->getHistoricalCandleDataRange: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get data with a 4-hour interval

Historical candles from 2025-01-01 to 2025-02-01 using unit `hours` and interval `4`.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/HistoryV3Api.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    HistoryV3Api api(client);

    try {
        auto response = api.getHistoricalCandleDataRange(
            to_string_t("NSE_EQ|INE848E01016"),
            to_string_t("hours"),
            4,
            to_string_t("2025-02-01"),
            to_string_t("2025-01-01")
        ).get();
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
        std::cerr << "Exception when calling HistoryV3Api->getHistoricalCandleDataRange: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get data with a daily interval

Historical candles from 2025-01-01 to 2025-03-01 using unit `days` and interval `1`.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/HistoryV3Api.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    HistoryV3Api api(client);

    try {
        auto response = api.getHistoricalCandleDataRange(
            to_string_t("NSE_EQ|INE848E01016"),
            to_string_t("days"),
            1,
            to_string_t("2025-03-01"),
            to_string_t("2025-01-01")
        ).get();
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
        std::cerr << "Exception when calling HistoryV3Api->getHistoricalCandleDataRange: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get data with a weekly interval

Historical candles from 2024-01-01 to 2025-01-01 using unit `weeks` and interval `1`.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/HistoryV3Api.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    HistoryV3Api api(client);

    try {
        auto response = api.getHistoricalCandleDataRange(
            to_string_t("NSE_EQ|INE848E01016"),
            to_string_t("weeks"),
            1,
            to_string_t("2025-01-01"),
            to_string_t("2024-01-01")
        ).get();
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
        std::cerr << "Exception when calling HistoryV3Api->getHistoricalCandleDataRange: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get data with a monthly interval

Historical candles from 2010-01-01 to 2025-01-01 using unit `months` and interval `1`.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/HistoryV3Api.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    HistoryV3Api api(client);

    try {
        auto response = api.getHistoricalCandleDataRange(
            to_string_t("NSE_EQ|INE848E01016"),
            to_string_t("months"),
            1,
            to_string_t("2025-01-01"),
            to_string_t("2010-01-01")
        ).get();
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
        std::cerr << "Exception when calling HistoryV3Api->getHistoricalCandleDataRange: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```
