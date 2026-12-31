## Get US funds

USD balances available to trade and withdraw.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/USStocksFundsApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;

int main() {
    auto client = upstox::client("{your_access_token}");
    USStocksFundsApi api(client);

    try {
        auto response = api.getUsFunds().get();
        if (!response->dataIsSet()) {
            std::cout << "no data returned" << std::endl;
        } else {
            std::cout << "available to trade (USD): " << response->getData()->getAvailableToTrade() << std::endl;
            std::cout << "exchange rate: " << response->getData()->getExchangeRate() << std::endl;
        }
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling USStocksFundsApi->getUsFunds: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```

## Get US holdings

Lists your US stock holdings with P&L.

```cpp
#include <iostream>
#include <iterator>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/USStocksPortfolioApi.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_utf8string;

int main() {
    auto client = upstox::client("{your_access_token}");
    USStocksPortfolioApi api(client);

    try {
        auto response = api.getUsHoldings().get();
        for (const auto& holding : response->getData()) {
            std::cout << to_utf8string(holding->getTradingSymbol()) << " " << holding->getQuantity() << " " << holding->getPnl() << std::endl;
        }
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "Exception when calling USStocksPortfolioApi->getUsHoldings: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    }
    return 0;
}
```
