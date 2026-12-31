// Places a Bull Butterfly (Bullish) options strategy on Nifty 50.
// Buys an ATM call, sells two ATM+1 calls, and buys an ATM+2 call for the next weekly expiry.
#include <cstdlib>
#include <iostream>
#include <iterator>
#include <memory>
#include <stdexcept>
#include <string>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/InstrumentsApi.h"
#include "upstox_cpp/api/OrderV3Api.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;
using utility::conversions::to_utf8string;

// Index whose options are traded; e.g. "Nifty Bank" or "SENSEX".
const char* const UNDERLYING = "Nifty 50";

// One option contract picked by findOption.
struct Leg {
    std::string instrumentKey;
    std::string tradingSymbol;
    int64_t lotSize;
};

// Returns the first UNDERLYING option matching the type, expiry and ATM offset.
static Leg findOption(const InstrumentsApi& api, const std::string& optionType, const std::string& expiry, int atmOffset) {
    auto response = api.searchInstrument(to_string_t(UNDERLYING), to_string_t("NSE"), to_string_t("FO"), to_string_t(optionType),
                                         to_string_t(expiry), atmOffset, boost::none, boost::none)
                        .get();
    if (response->getData().empty()) {
        throw std::runtime_error("No " + optionType + " option found for expiry=" + expiry + " atm_offset=" + std::to_string(atmOffset));
    }
    auto data = response->getData().front();
    return Leg{to_utf8string(data->getInstrumentKey()), to_utf8string(data->getTradingSymbol()), data->getLotSize()};
}

// Places a MARKET delivery order for lots x lot size of the leg and prints the order ids.
static void placeOrder(const OrderV3Api& api, const Leg& leg, int lots, const std::string& transactionType, const std::string& label) {
    auto body = std::make_shared<PlaceOrderV3Request>();
    body->setQuantity(static_cast<int32_t>(leg.lotSize * lots));
    body->setProduct(to_string_t("D"));
    body->setValidity(to_string_t("DAY"));
    body->setPrice(0);
    body->setInstrumentToken(to_string_t(leg.instrumentKey));
    body->setOrderType(to_string_t("MARKET"));
    body->setTransactionType(to_string_t(transactionType));
    body->setDisclosedQuantity(0);
    body->setTriggerPrice(0);
    body->setIsAmo(false);
    body->setMarketProtection(-1);
    auto response = api.placeOrder(body, boost::none).get();
    std::cout << label << " Order ID: [";
    if (response->getData()) {
        const auto ids = response->getData()->getOrderIds();
        for (std::size_t i = 0; i < ids.size(); i++) {
            std::cout << (i ? " " : "") << to_utf8string(ids[i]);
        }
    }
    std::cout << "]" << std::endl;
}

int main() {
    const char* token = std::getenv("UPSTOX_ACCESS_TOKEN");
    if (token == nullptr || *token == '\0') {
        std::cerr << "Set UPSTOX_ACCESS_TOKEN to your Upstox access token" << std::endl;
        return 1;
    }
    auto client = upstox::client(token);
    InstrumentsApi instruments(client);
    OrderV3Api orders(client);

    // Stops at the first failure, so no further legs are placed
    try {
        // Step 1: Find all three strikes
        Leg lowerLong = findOption(instruments, "CE", "next_week", 0);
        std::cout << "Lower long  (ATM)   - Trading symbol : " << lowerLong.tradingSymbol << std::endl;

        Leg middleShort = findOption(instruments, "CE", "next_week", 1);
        std::cout << "Middle short (ATM+1) - Trading symbol : " << middleShort.tradingSymbol << std::endl;

        Leg upperLong = findOption(instruments, "CE", "next_week", 2);
        std::cout << "Upper long  (ATM+2) - Trading symbol : " << upperLong.tradingSymbol << std::endl;

        // Step 2: Buy the lower call (ATM)
        placeOrder(orders, lowerLong, 1, "BUY", "Lower long call order placed successfully.");

        // Step 3: Sell two middle calls (ATM+1)
        placeOrder(orders, middleShort, 2, "SELL", "Middle short call order placed successfully.");

        // Step 4: Buy the upper call (ATM+2)
        placeOrder(orders, upperLong, 1, "BUY", "Upper long call order placed successfully.");
    } catch (const ApiException& e) {
        std::string error;
        if (e.getContent()) {
            error.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
        }
        std::cerr << "API error: HTTP " << e.error_code().value() << " " << error << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }
    return 0;
}
