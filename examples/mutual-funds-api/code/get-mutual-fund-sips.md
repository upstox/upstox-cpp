## Get all mutual fund SIPs

Lists your SIPs.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/MutualFundApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    auto client = upstox::client("{your_access_token}");
    MutualFundApi api(client);

    try {
        auto response = api.getMutualFundSips(boost::none, boost::none).get();
        std::cout << upstox::serializeJson(response->toJson()) << std::endl;
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling MutualFundApi->getMutualFundSips: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get mutual fund SIPs with pagination

Lists the first page of 10 SIPs.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/MutualFundApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    auto client = upstox::client("{your_access_token}");
    MutualFundApi api(client);

    try {
        auto response = api.getMutualFundSips(1, 10).get();
        std::cout << upstox::serializeJson(response->toJson()) << std::endl;
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling MutualFundApi->getMutualFundSips: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```
