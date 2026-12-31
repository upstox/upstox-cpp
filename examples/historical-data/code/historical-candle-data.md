## Get historical candle data with a 1-minute interval

V2 `1minute` candles between 2023-11-12 and 2023-11-13.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/HistoryApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    HistoryApi api(client);

    try {
        auto response = api.getHistoricalCandleDataRange(
            to_string_t("NSE_EQ|INE669E01016"),
            to_string_t("1minute"),
            to_string_t("2023-11-13"),
            to_string_t("2023-11-12")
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
        std::cerr << "Exception when calling HistoryApi->getHistoricalCandleDataRange: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get data with a 30-minute interval

V2 `30minute` candles between 2023-11-12 and 2023-11-13.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/HistoryApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    HistoryApi api(client);

    try {
        auto response = api.getHistoricalCandleDataRange(
            to_string_t("NSE_EQ|INE669E01016"),
            to_string_t("30minute"),
            to_string_t("2023-11-13"),
            to_string_t("2023-11-12")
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
        std::cerr << "Exception when calling HistoryApi->getHistoricalCandleDataRange: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get data with a daily interval

V2 `day` candles between 2023-11-12 and 2023-11-13.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/HistoryApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    HistoryApi api(client);

    try {
        auto response = api.getHistoricalCandleDataRange(
            to_string_t("NSE_EQ|INE669E01016"),
            to_string_t("day"),
            to_string_t("2023-11-13"),
            to_string_t("2023-11-12")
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
        std::cerr << "Exception when calling HistoryApi->getHistoricalCandleDataRange: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get data with a weekly interval

V2 `week` candles between 2023-10-13 and 2023-11-13.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/HistoryApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    HistoryApi api(client);

    try {
        auto response = api.getHistoricalCandleDataRange(
            to_string_t("NSE_EQ|INE669E01016"),
            to_string_t("week"),
            to_string_t("2023-11-13"),
            to_string_t("2023-10-13")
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
        std::cerr << "Exception when calling HistoryApi->getHistoricalCandleDataRange: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get data with a monthly interval

V2 `month` candles between 2022-10-13 and 2023-11-13.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/HistoryApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    HistoryApi api(client);

    try {
        auto response = api.getHistoricalCandleDataRange(
            to_string_t("NSE_EQ|INE669E01016"),
            to_string_t("month"),
            to_string_t("2023-11-13"),
            to_string_t("2022-10-13")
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
        std::cerr << "Exception when calling HistoryApi->getHistoricalCandleDataRange: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get historical candle data with a 1-minute interval

V2 `1minute` candles up to 2023-11-13 (no from date).

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/HistoryApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    HistoryApi api(client);

    try {
        auto response = api.getHistoricalCandleData(
            to_string_t("NSE_EQ|INE669E01016"),
            to_string_t("1minute"),
            to_string_t("2023-11-13")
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
        std::cerr << "Exception when calling HistoryApi->getHistoricalCandleData: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get data with a 30-minute interval

V2 `30minute` candles up to 2023-11-13 (no from date).

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/HistoryApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    HistoryApi api(client);

    try {
        auto response = api.getHistoricalCandleData(
            to_string_t("NSE_EQ|INE669E01016"),
            to_string_t("30minute"),
            to_string_t("2023-11-13")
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
        std::cerr << "Exception when calling HistoryApi->getHistoricalCandleData: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get data with a daily interval

V2 `day` candles up to 2023-11-13 (no from date).

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/HistoryApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    HistoryApi api(client);

    try {
        auto response = api.getHistoricalCandleData(
            to_string_t("NSE_EQ|INE669E01016"),
            to_string_t("day"),
            to_string_t("2023-11-13")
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
        std::cerr << "Exception when calling HistoryApi->getHistoricalCandleData: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get data with a weekly interval

V2 `week` candles up to 2023-11-13 (no from date).

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/HistoryApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    HistoryApi api(client);

    try {
        auto response = api.getHistoricalCandleData(
            to_string_t("NSE_EQ|INE669E01016"),
            to_string_t("week"),
            to_string_t("2023-11-13")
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
        std::cerr << "Exception when calling HistoryApi->getHistoricalCandleData: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get data with a monthly interval

V2 `month` candles up to 2023-11-13 (no from date).

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/HistoryApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    HistoryApi api(client);

    try {
        auto response = api.getHistoricalCandleData(
            to_string_t("NSE_EQ|INE669E01016"),
            to_string_t("month"),
            to_string_t("2023-11-13")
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
        std::cerr << "Exception when calling HistoryApi->getHistoricalCandleData: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```
