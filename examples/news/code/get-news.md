## Get news by instrument keys

News articles for one or more instrument keys.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/NewsApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    NewsApi api(client);

    try {
        auto response = api.getNews(to_string_t("instrument_keys"), to_string_t("NSE_EQ|INE669E01016"), boost::none, boost::none).get();
        std::cout << upstox::serializeJson(response->toJson()) << std::endl;
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling NewsApi->getNews: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get news by instrument keys with pagination

First page of 10 articles for an instrument key.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/NewsApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    NewsApi api(client);

    try {
        auto response = api.getNews(to_string_t("instrument_keys"), to_string_t("NSE_EQ|INE669E01016"), 1, 10).get();
        std::cout << upstox::serializeJson(response->toJson()) << std::endl;
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling NewsApi->getNews: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get news by positions

News for the instruments in your open positions.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/NewsApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    NewsApi api(client);

    try {
        auto response = api.getNews(to_string_t("positions"), boost::none, boost::none, boost::none).get();
        std::cout << upstox::serializeJson(response->toJson()) << std::endl;
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling NewsApi->getNews: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get news by holdings

News for the instruments in your holdings.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/NewsApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    NewsApi api(client);

    try {
        auto response = api.getNews(to_string_t("holdings"), boost::none, boost::none, boost::none).get();
        std::cout << upstox::serializeJson(response->toJson()) << std::endl;
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling NewsApi->getNews: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```
