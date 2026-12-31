// Places a Short Iron Condor (Neutral) options strategy on Nifty 50.
// Sells an OTM call (ATM+1) and an OTM put (ATM-1), and buys a further OTM call (ATM+2) and put (ATM-2) as wings for the next weekly expiry.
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
        // Step 1: Find all four legs
        Leg shortCall = findOption(instruments, "CE", "next_week", 1);
        std::cout << "Short call  (ATM+1) - Trading symbol : " << shortCall.tradingSymbol << std::endl;

        Leg longCall = findOption(instruments, "CE", "next_week", 2);
        std::cout << "Long call   (ATM+2) - Trading symbol : " << longCall.tradingSymbol << std::endl;

        Leg shortPut = findOption(instruments, "PE", "next_week", -1);
        std::cout << "Short put   (ATM-1) - Trading symbol : " << shortPut.tradingSymbol << std::endl;

        Leg longPut = findOption(instruments, "PE", "next_week", -2);
        std::cout << "Long put    (ATM-2) - Trading symbol : " << longPut.tradingSymbol << std::endl;

        // Step 2: Sell the OTM call (ATM+1)
        placeOrder(orders, shortCall, 1, "SELL", "Short call order placed successfully.");

        // Step 3: Buy the further OTM call wing (ATM+2)
        placeOrder(orders, longCall, 1, "BUY", "Long call order placed successfully.");

        // Step 4: Sell the OTM put (ATM-1)
        placeOrder(orders, shortPut, 1, "SELL", "Short put order placed successfully.");

        // Step 5: Buy the further OTM put wing (ATM-2)
        placeOrder(orders, longPut, 1, "BUY", "Long put order placed successfully.");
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
