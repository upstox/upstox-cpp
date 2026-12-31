// Places a Batman (Neutral) options strategy on Nifty 50.
// A double-butterfly strategy combining a call butterfly and a put butterfly around ATM.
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
        // Step 1: Fetch all required instruments
        Leg atmCall = findOption(instruments, "CE", "next_week", 0);
        std::cout << "ATM call      - Trading symbol : " << atmCall.tradingSymbol << std::endl;

        Leg otm1Call = findOption(instruments, "CE", "next_week", 1);
        std::cout << "ATM+1 call    - Trading symbol : " << otm1Call.tradingSymbol << std::endl;

        Leg otm2Call = findOption(instruments, "CE", "next_week", 2);
        std::cout << "ATM+2 call    - Trading symbol : " << otm2Call.tradingSymbol << std::endl;

        Leg atmPut = findOption(instruments, "PE", "next_week", 0);
        std::cout << "ATM put       - Trading symbol : " << atmPut.tradingSymbol << std::endl;

        Leg otm1Put = findOption(instruments, "PE", "next_week", -1);
        std::cout << "ATM-1 put     - Trading symbol : " << otm1Put.tradingSymbol << std::endl;

        Leg otm2Put = findOption(instruments, "PE", "next_week", -2);
        std::cout << "ATM-2 put     - Trading symbol : " << otm2Put.tradingSymbol << std::endl;

        // Step 2: Place all legs
        // Leg 1: Buy ATM call (1x)
        placeOrder(orders, atmCall, 1, "BUY", "ATM call order placed successfully.");

        // Leg 2: Sell ATM+1 call (2x)
        placeOrder(orders, otm1Call, 2, "SELL", "ATM+1 call order placed successfully.");

        // Leg 3: Buy ATM+2 call (1x)
        placeOrder(orders, otm2Call, 1, "BUY", "ATM+2 call order placed successfully.");

        // Leg 4: Buy ATM put (1x)
        placeOrder(orders, atmPut, 1, "BUY", "ATM put order placed successfully.");

        // Leg 5: Sell ATM-1 put (2x)
        placeOrder(orders, otm1Put, 2, "SELL", "ATM-1 put order placed successfully.");

        // Leg 6: Buy ATM-2 put (1x)
        placeOrder(orders, otm2Put, 1, "BUY", "ATM-2 put order placed successfully.");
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
