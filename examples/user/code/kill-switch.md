## Get kill switch status

Kill switch state of every segment.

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
        auto response = api.getKillSwitch().get();
        std::cout << upstox::serializeJson(response->toJson()) << std::endl;
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling UserApi->getKillSwitch: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Update kill switch

Disables trading in the NSE_EQ and NSE_FO segments.

```cpp
#include <iostream>
#include <iterator>
#include <memory>
#include <string>
#include <vector>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/UserApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;

int main() {
    auto client = upstox::client("{your_access_token}");
    UserApi api(client);

    std::vector<std::shared_ptr<KillSwitchSegmentUpdateRequest>> segments;
    auto segment1 = std::make_shared<KillSwitchSegmentUpdateRequest>();
    segment1->setSegment(to_string_t("NSE_EQ"));
    segment1->setAction(to_string_t("DISABLE"));
    segments.push_back(segment1);
    auto segment2 = std::make_shared<KillSwitchSegmentUpdateRequest>();
    segment2->setSegment(to_string_t("NSE_FO"));
    segment2->setAction(to_string_t("DISABLE"));
    segments.push_back(segment2);

    try {
        auto response = api.updateKillSwitch(segments).get();
        std::cout << upstox::serializeJson(response->toJson()) << std::endl;
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling UserApi->updateKillSwitch: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```
