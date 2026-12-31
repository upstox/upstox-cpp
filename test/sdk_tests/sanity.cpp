// sanity.cpp: port of the C SDK's test/sdk_tests/sanity.c (itself a port of Python's sanity.py); calls the live API.
// Calls, order, checks and expected error codes match sanity.c; IPO, payout and account-setting writes stay off via constants.
#include <ctime>
#include <initializer_list>
#include <iostream>
#include <iterator>
#include <memory>
#include <string>
#include <vector>

#include <boost/optional.hpp>
#include <cpprest/json.h>

#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/ChargeApi.h"
#include "upstox_cpp/api/ExpiredInstrumentApi.h"
#include "upstox_cpp/api/FundamentalsApi.h"
#include "upstox_cpp/api/HistoryApi.h"
#include "upstox_cpp/api/HistoryV3Api.h"
#include "upstox_cpp/api/IPOApi.h"
#include "upstox_cpp/api/InstrumentsApi.h"
#include "upstox_cpp/api/LoginApi.h"
#include "upstox_cpp/api/MarketApi.h"
#include "upstox_cpp/api/MarketHolidaysAndTimingsApi.h"
#include "upstox_cpp/api/MarketQuoteApi.h"
#include "upstox_cpp/api/MarketQuoteV3Api.h"
#include "upstox_cpp/api/MutualFundApi.h"
#include "upstox_cpp/api/NewsApi.h"
#include "upstox_cpp/api/OptionsApi.h"
#include "upstox_cpp/api/OrderApi.h"
#include "upstox_cpp/api/OrderV3Api.h"
#include "upstox_cpp/api/PortfolioApi.h"
#include "upstox_cpp/api/PostTradeApi.h"
#include "upstox_cpp/api/TradeProfitAndLossApi.h"
#include "upstox_cpp/api/USMarketHolidaysAndTimingsApi.h"
#include "upstox_cpp/api/USStocksChargesApi.h"
#include "upstox_cpp/api/USStocksFundsApi.h"
#include "upstox_cpp/api/USStocksOrderApi.h"
#include "upstox_cpp/api/USStocksPortfolioApi.h"
#include "upstox_cpp/api/UserApi.h"
#include "upstox_cpp/model/FamilyMemberData.h"
#include "upstox_cpp/model/MutualFundHoldingData.h"
#include "upstox_cpp/model/MutualFundMetaData.h"
#include "upstox_cpp/model/MutualFundOrderData.h"
#include "upstox_cpp/model/MutualFundSipData.h"
#include "upstox_cpp/model/NewsResponseMetaData.h"
#include "upstox_cpp/model/NewsResponsePageData.h"
#include "upstox_cpp/model/Pagination.h"
#include "upstox_cpp/upstox.h"
#include "data_token.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;
using utility::conversions::to_utf8string;

namespace {

// Same switches as sanity.py: IPO apply/cancel blocks funds via UPI, payout writes move real money.
constexpr bool RUN_DESTRUCTIVE_IPO_TESTS = false;
constexpr bool RUN_DESTRUCTIVE_PAYOUT_TESTS = false;
// update_user_ip/update_kill_switch change the account's static IP and kill switch.
constexpr bool RUN_ACCOUNT_SETTING_TESTS = false;

// Vodafone Idea, the instrument most Python calls use.
#define IDEA_KEY "NSE_EQ|INE669E01016"
#define NIFTY_KEY "NSE_INDEX|Nifty 50"
// Python's sanity tag for bulk cancel/exit.
#define PYTHON_TAG "sdk_python_tag"

std::shared_ptr<ApiClient> c;
int checks = 0, failed = 0;
// HTTP status and body of the last failed call, the counterpart of C's response_code/errorBody.
int lastStatus = 0;
std::string lastBody;

utility::string_t S(const std::string& s) { return to_string_t(s); }

const utility::string_t ALGO = S(data_token::ALGO_NAME);

// ---- reporting -------------------------------------------------------------

// Counts a failure and prints msg.
void failMsg(const std::string& msg) {
    failed++;
    std::cout << msg << "\n";
}

// Counts a failed call and prints msg with the HTTP status and error body.
void failCall(const std::string& msg) {
    failed++;
    std::cout << msg << ": HTTP " << lastStatus << " " << (lastBody.empty() ? "(no response)" : lastBody) << "\n";
}

// Runs f().get(); on an exception records status/body and returns nullptr.
template <typename F>
auto attempt(F f) -> decltype(f().get()) {
    lastStatus = 0;
    lastBody.clear();
    try {
        return f().get();
    } catch (const ApiException& e) {
        lastStatus = e.error_code().value();
        if (auto in = e.getContent()) {
            lastBody.assign(std::istreambuf_iterator<char>(*in), std::istreambuf_iterator<char>());
        }
        if (lastBody.empty()) {
            lastBody = e.what();
        }
    } catch (const std::exception& e) {
        lastBody = e.what();
    }
    return nullptr;
}

// Status success and data set, C's GOOD().
template <typename T>
bool good(const std::shared_ptr<T>& r) {
    return r && r->getStatus() == S("success") && r->dataIsSet();
}

// Prints label followed by r as JSON, like Python's print(api_response).
template <typename T>
void show(const std::string& label, const std::shared_ptr<T>& r) {
    std::cout << label << upstox::serializeJson(r->toJson()) << "\n";
}

// Counts one response check: excMsg when the call failed, msg when status or data is wrong.
void checkResponse(bool returned, bool isGood, const std::string& excMsg, const std::string& msg) {
    checks++;
    if (!returned) {
        failCall(excMsg);
    } else if (!isGood) {
        failMsg(msg);
    }
}

// Counts an in-memory model check.
void checkModel(bool isGood, const std::string& msg) {
    checks++;
    if (!isGood) {
        failMsg(msg);
    }
}

// True when the last error body's errors[0].errorCode (or error_code) is in codes.
bool hasCode(std::initializer_list<const char*> codes) {
    try {
        const auto body = web::json::value::parse(S(lastBody));
        if (!body.has_field(S("errors")) || !body.at(S("errors")).is_array() || body.at(S("errors")).size() == 0) {
            return false;
        }
        const auto& first = body.at(S("errors")).at(0);
        const auto key = first.has_string_field(S("errorCode")) ? S("errorCode") : S("error_code");
        if (!first.has_string_field(key)) {
            return false;
        }
        const std::string code = to_utf8string(first.at(key).as_string());
        for (const char* want : codes) {
            if (code == want) {
                return true;
            }
        }
    } catch (const std::exception&) {
        // a non-JSON body has no code
    }
    return false;
}

enum Probe { PROBE_FAILED, PROBE_SUCCESS, PROBE_EXPECTED_ERROR };

// Counts an expected-error probe: passes on success or on one of codes.
Probe expectCodes(bool returned, const std::string& msg, std::initializer_list<const char*> codes) {
    checks++;
    if (returned) {
        return PROBE_SUCCESS;
    }
    if (hasCode(codes)) {
        return PROBE_EXPECTED_ERROR;
    }
    failCall(msg);
    return PROBE_FAILED;
}

// Prints Python's "[ok] <name>: ..." line for a passing algo-name probe.
void reportAlgo(Probe result, const std::string& name) {
    if (result == PROBE_SUCCESS) {
        std::cout << "[ok] " << name << ": Success\n";
    } else if (result == PROBE_EXPECTED_ERROR) {
        std::cout << "[ok] " << name << ": Expected error response\n";
    }
}

// A call that must succeed with status success and data set.
template <typename F>
void ok(F f, const std::string& excMsg, const std::string& msg) {
    auto r = attempt(f);
    checkResponse(r != nullptr, good(r), excMsg, msg);
}

// ok plus an extra condition on the response.
template <typename F, typename Cond>
void okIf(F f, Cond cond, const std::string& excMsg, const std::string& msg) {
    auto r = attempt(f);
    checkResponse(r != nullptr, good(r) && cond(*r), excMsg, msg);
}

// An expected-error probe; a successful response is printed like Python's print(api_response).
template <typename F>
void expect(F f, const std::string& msg, std::initializer_list<const char*> codes) {
    auto r = attempt(f);
    if (expectCodes(r != nullptr, msg, codes) == PROBE_SUCCESS) {
        show("", r);
    }
}

// expect for the algo-name block, printing Python's "[ok]" lines.
template <typename F>
void expectAlgo(F f, const std::string& name, const std::string& msg, std::initializer_list<const char*> codes) {
    auto r = attempt(f);
    reportAlgo(expectCodes(r != nullptr, msg, codes), name);
}

// An expected-error probe whose success must also have status success and data.
template <typename F>
void expectOk(F f, const std::string& msg, const std::string& statusMsg, std::initializer_list<const char*> codes) {
    auto r = attempt(f);
    if (expectCodes(r != nullptr, msg, codes) == PROBE_SUCCESS && !good(r)) {
        failMsg(statusMsg);
    }
}

// Prints the response after label; an error counts as a failure only when errFails.
template <typename F>
void showCall(F f, const std::string& label, const std::string& excMsg, bool errFails) {
    auto r = attempt(f);
    checks++;
    if (r != nullptr) {
        show(label, r);
    } else if (errFails) {
        failCall(excMsg);
    } else {
        std::cout << excMsg << ": HTTP " << lastStatus << " " << lastBody << "\n";
    }
}

// ---- request and model building ---------------------------------------------

// Parses json into a new model (nullptr, with a message, when it does not parse).
template <typename M>
std::shared_ptr<M> parse(const char* name, const std::string& json) {
    auto m = std::make_shared<M>();
    bool parsed = false;
    try {
        parsed = m->fromJson(web::json::value::parse(S(json)));
    } catch (const std::exception&) {
        parsed = false;
    }
    if (!parsed) {
        std::cout << "could not build " << name << " from " << json << "\n";
        return nullptr;
    }
    return m;
}

// Parses a JSON array into a list of models, skipping elements that do not parse.
template <typename M>
std::vector<std::shared_ptr<M>> parseList(const char* name, const std::string& json) {
    std::vector<std::shared_ptr<M>> out;
    try {
        // Keep the parsed value alive: as_array() returns a reference into it
        const auto array = web::json::value::parse(S(json));
        for (const auto& e : array.as_array()) {
            auto m = std::make_shared<M>();
            if (m->fromJson(e)) {
                out.push_back(m);
            } else {
                std::cout << "could not build " << name << " from " << json << "\n";
            }
        }
    } catch (const std::exception&) {
        std::cout << "could not build " << name << " from " << json << "\n";
    }
    return out;
}

#define PARSE(type, json) parse<type>(#type, json)
#define PARSE_LIST(type, json) parseList<type>(#type, json)

// Builds a model from json and checks cond on it (as m).
#define MODEL(type, json, cond, msg)                                     \
    do {                                                                 \
        auto mp_ = PARSE(type, json);                                    \
        checkModel(mp_ != nullptr && [](const type& m) { return (cond); }(*mp_), msg); \
    } while (0)

// Python's "<Model>() is None" instantiation check.
#define MODEL_NEW(type, msg) MODEL(type, "{}", ((void)m, true), msg)

// Python's "<Model>(status=\"success\")" status check.
#define MODEL_STATUS(type, msg) MODEL(type, "{\"status\":\"success\"}", m.getStatus() == S("success"), msg)

template <typename T>
std::shared_ptr<T> first(const std::vector<std::shared_ptr<T>>& v) {
    return v.empty() ? nullptr : v.front();
}

// The current time shifted to IST, as a broken-down UTC time.
std::tm nowIst() {
    std::time_t now = std::time(nullptr) + 5 * 3600 + 1800;
    std::tm t{};
#ifdef _WIN32
    gmtime_s(&t, &now);
#else
    gmtime_r(&now, &t);
#endif
    return t;
}

// Mirrors Python's is_within_market_hours (09:00-15:30), in IST.
bool inMarketHours() {
    std::tm t = nowIst();
    int m = t.tm_hour * 60 + t.tm_min;
    return m >= 9 * 60 && m <= 15 * 60 + 30;
}

// ---- orders this run places -------------------------------------------------

// Orders and GTTs placed by this run; cleanup() cancels them so a live run leaves nothing open.
std::vector<utility::string_t> placedOrders;
std::vector<utility::string_t> placedGtts;

void record(const std::shared_ptr<PlaceOrderResponse>& r) {
    if (r && r->getData()) placedOrders.push_back(r->getData()->getOrderId());
}
void record(const std::shared_ptr<MultiOrderResponse>& r) {
    if (r) for (const auto& d : r->getData()) if (d) placedOrders.push_back(d->getOrderId());
}
void record(const std::shared_ptr<PlaceOrderV3Response>& r) {
    if (r && r->getData()) for (const auto& id : r->getData()->getOrderIds()) placedOrders.push_back(id);
}
void record(const std::shared_ptr<GttTriggerOrderResponse>& r) {
    if (r && r->getData()) for (const auto& id : r->getData()->getGttOrderIds()) placedGtts.push_back(id);
}

// Records the IDs in a place call's response before returning it.
template <typename T>
pplx::task<std::shared_ptr<T>> tracked(pplx::task<std::shared_ptr<T>> task) {
    return task.then([](std::shared_ptr<T> r) {
        record(r);
        return r;
    });
}

// Today's date in IST as YYYY-MM-DD.
std::string todayIst() {
    std::tm t = nowIst();
    char out[11];
    std::strftime(out, sizeof out, "%Y-%m-%d", &t);
    return out;
}

// The last complete April-March financial year; the API only accepts a range inside one recent year.
void lastFinancialYear(const std::string& today, std::string& start, std::string& end) {
    int year = std::stoi(today.substr(0, 4)), month = std::stoi(today.substr(5, 2));
    int endYear = month >= 4 ? year : year - 1;
    start = std::to_string(endYear - 1) + "-04-01";
    end = std::to_string(endYear) + "-03-31";
}

// The nearest NIFTY expiry on or after today, from get_option_contracts; empty when none.
std::string nearestNiftyExpiry(const std::string& today) {
    OptionsApi api(c);
    auto r = attempt([&] { return api.getOptionContracts(S(NIFTY_KEY), boost::none); });
    std::string best;
    if (r != nullptr) {
        for (const auto& i : r->getData()) {
            std::string e = to_utf8string(i->getExpiry()).substr(0, 10);
            if (!e.empty() && e >= today && (best.empty() || e < best)) {
                best = e;
            }
        }
    }
    return best;
}

// ---- request bodies -----------------------------------------------------------

#define PLACE_ORDER_JSON                                                          \
    "{\"quantity\":1,\"product\":\"D\",\"validity\":\"DAY\",\"price\":5.0,\"tag\":\"string\","   \
    "\"instrument_token\":\"NSE_EQ|INE528G01035\",\"order_type\":\"LIMIT\",\"transaction_type\":\"BUY\"," \
    "\"disclosed_quantity\":0,\"trigger_price\":0.0}"

// Python's two-leg Vodafone Idea basket; price is leg 1's limit price. is_amo is left out: the API sets it.
#define MULTI_ORDER_JSON(price)                                                   \
    "[{\"quantity\":1,\"product\":\"I\",\"validity\":\"DAY\",\"price\":" price ",\"tag\":\"kg_python_sdk\"," \
    "\"slice\":false,\"instrument_token\":\"" IDEA_KEY "\",\"order_type\":\"LIMIT\",\"transaction_type\":\"BUY\"," \
    "\"disclosed_quantity\":0,\"trigger_price\":0,\"correlation_id\":\"1\"},"  \
    "{\"quantity\":1,\"product\":\"D\",\"validity\":\"DAY\",\"price\":8.9,\"tag\":\"kg_python_sdk1\"," \
    "\"slice\":false,\"instrument_token\":\"" IDEA_KEY "\",\"order_type\":\"LIMIT\",\"transaction_type\":\"BUY\"," \
    "\"disclosed_quantity\":0,\"trigger_price\":0,\"correlation_id\":\"2\"}]"

#define MODIFY_ORDER_JSON(qty, price, id)                                         \
    "{\"quantity\":" qty ",\"validity\":\"DAY\",\"price\":" price ",\"order_id\":\"" id "\","  \
    "\"order_type\":\"LIMIT\",\"disclosed_quantity\":0,\"trigger_price\":0}"

#define PLACE_V3_JSON                                                             \
    "{\"quantity\":1,\"product\":\"D\",\"validity\":\"DAY\",\"price\":9.12,\"tag\":\"string\"," \
    "\"instrument_token\":\"" IDEA_KEY "\",\"order_type\":\"LIMIT\",\"transaction_type\":\"BUY\"," \
    "\"disclosed_quantity\":0,\"trigger_price\":0.0,\"slice\":true}"

// Python's three-leg GTT on Vodafone Idea with the given entry trigger.
#define GTT_JSON(entry_type, entry)                                               \
    "{\"type\":\"MULTIPLE\",\"instrument_token\":\"" IDEA_KEY "\",\"product\":\"D\",\"quantity\":1," \
    "\"transaction_type\":\"BUY\",\"rules\":["                                    \
    "{\"strategy\":\"ENTRY\",\"trigger_type\":\"" entry_type "\",\"trigger_price\":" entry "}," \
    "{\"strategy\":\"TARGET\",\"trigger_type\":\"IMMEDIATE\",\"trigger_price\":9}," \
    "{\"strategy\":\"STOPLOSS\",\"trigger_type\":\"IMMEDIATE\",\"trigger_price\":5}]}"

// Python's entry/target/trailing-stop rules for the MTF GTT.
#define TSL_RULES_JSON                                                            \
    "[{\"strategy\":\"ENTRY\",\"trigger_type\":\"BELOW\",\"trigger_price\":60},"  \
    "{\"strategy\":\"TARGET\",\"trigger_type\":\"IMMEDIATE\",\"trigger_price\":90}," \
    "{\"strategy\":\"STOPLOSS\",\"trigger_type\":\"IMMEDIATE\",\"trigger_price\":50,\"trailing_gap\":3}]"

#define TSL_GTT_JSON                                                              \
    "{\"type\":\"MULTIPLE\",\"instrument_token\":\"NSE_EQ|INE584A01023\",\"product\":\"MTF\",\"quantity\":1," \
    "\"transaction_type\":\"BUY\",\"rules\":" TSL_RULES_JSON "}"

// Non-existent IDs Python uses for not-found probes.
#define MISSING_GTT_MODIFY_JSON                                                   \
    "{\"type\":\"MULTIPLE\",\"gtt_order_id\":\"GTT-C2503030018840\",\"quantity\":2,\"rules\":" TSL_RULES_JSON "}"
#define MISSING_GTT_CANCEL_JSON "{\"gtt_order_id\":\"GTT-C250303008840\"}"
#define MISSING_V3_MODIFY_JSON MODIFY_ORDER_JSON("1", "9.12", "25030310405859")
#define MISSING_V3_CANCEL_ID "2501211050101"

#define US_ESTIMATE_JSON \
    "{\"quantity\":1,\"instrument_key\":\"US_EQ|COUR\",\"transaction_type\":\"BUY\",\"order_type\":\"MARKET\"}"

// ---- sections, in sanity.py order ----------------------------------------------

// UserApi block: profile, funds, static IPs and kill switch.
void user() {
    UserApi api(c);
    ok([&] { return api.getProfile(); },
       "Exception when calling UserApi->get_user_fund_margin", "error in get profile API");
    ok([&] { return api.getUserFundMargin(boost::none); },
       "Exception when calling UserApi->get_user_fund_margin", "Wrong response from get funds and margin");
    ok([&] { return api.getUserFundMarginV3(); },
       "Exception when calling UserApi->get_user_fund_margin_v3", "Wrong response from get_user_fund_margin_v3");
    ok([&] { return api.getUserIps(); },
       "Exception when calling UserApi->get_user_ips", "Wrong response from get_user_ips");

    ok([&] { return api.getKillSwitch(); },
       "Exception when calling UserApi->get_kill_switch", "Wrong response from get_kill_switch");

    if (!RUN_ACCOUNT_SETTING_TESTS) {
        return;
    }
    auto ip = PARSE(UpdateUserIpRequest, "{\"primary_ip\":\"1.2.3.4\"}");
    expectOk([&] { return api.updateUserIp(ip); },
             "update_user_ip giving wrong response", "Wrong response from update_user_ip",
             {"UDAPI100068", "UDAPI100069", "UDAPI1182"});

    auto ks = PARSE_LIST(KillSwitchSegmentUpdateRequest, "[{\"segment\":\"NSE_EQ\",\"action\":\"DISABLE\"}]");
    ok([&] { return api.updateKillSwitch(ks); },
       "Exception when calling UserApi->update_kill_switch", "Wrong response from update_kill_switch");
}

// ChargeApi block: brokerage and margin.
void charge() {
    ChargeApi api(c);
    okIf([&] { return api.getBrokerage(S(IDEA_KEY), 10, S("D"), S("BUY"), 13.4); },
         [](const GetBrokerageResponse& r) { return r.getData()->chargesIsSet(); },
         "Exception when calling ChargeApi->get_brokerage", "Brokerage giving wrong response");

    auto margin = PARSE(MarginRequest, "{\"instruments\":["
          "{\"instrument_key\":\"NSE_EQ|INE528G01035\",\"quantity\":12,\"product\":\"D\",\"transaction_type\":\"BUY\"},"
          "{\"instrument_key\":\"NSE_EQ|INE002A01018\",\"quantity\":1,\"product\":\"D\",\"transaction_type\":\"BUY\"}]}");
    ok([&] { return api.postMargin(margin); }, "Exception when calling Margin API", "error in margin api");
}

// Cancels the orders and GTTs placed so far; orders that were already rejected or done (UDAPI100040) are fine.
void cleanup() {
    OrderApi orders(c);
    OrderV3Api v3(c);
    for (const auto& id : placedOrders) {
        auto cancel = [&] { return attempt([&] { return orders.cancelOrder(id, ALGO); }); };
        // One retry when the request never reached the API (HTTP 0)
        if (cancel() != nullptr || (lastStatus == 0 && cancel() != nullptr)) continue;
        if (lastBody.find("UDAPI100040") == std::string::npos) {
            failCall("cleanup: could not cancel order " + to_utf8string(id));
        }
    }
    for (const auto& id : placedGtts) {
        auto request = std::make_shared<GttCancelOrderRequest>();
        request->setGttOrderId(id);
        auto cancel = [&] { return attempt([&] { return v3.cancelGTTOrder(request, boost::none, ALGO); }); };
        if (cancel() == nullptr && !(lastStatus == 0 && cancel() != nullptr)) {
            failCall("cleanup: could not cancel GTT " + to_utf8string(id));
        }
    }
    if (!placedOrders.empty() || !placedGtts.empty()) {
        std::cout << "cleanup: " << placedOrders.size() << " orders and " << placedGtts.size() << " GTTs placed by this run\n";
    }
    placedOrders.clear();
    placedGtts.clear();
}

// A place call: must succeed in market hours; outside them the API rejects orders with a 400, which is expected.
template <typename F>
void placeCall(F f, const std::string& label, const std::string& excMsg) {
    auto r = attempt(f);
    checks++;
    if (r != nullptr) {
        show(label, r);
    } else if (lastStatus == 400 && !inMarketHours()) {
        std::cout << "[ok] expected 400 outside market hours (" << excMsg << ")\n";
    } else {
        failCall(excMsg);
    }
}

// OrderApi (v2) block.
void orders() {
    OrderApi api(c);
    auto place = PARSE(PlaceOrderRequest, PLACE_ORDER_JSON);
    auto placed = attempt([&] { return tracked(api.placeOrder(place, ALGO)); });
    checks++;
    if (placed != nullptr) {
        if (inMarketHours() && !good(placed)) {
            failMsg("error in place order");
        }
    } else if (lastStatus == 400 && !inMarketHours()) {
        std::cout << "[ok] place order: expected 400 outside market hours\n";
    } else {
        failCall("exception in place order");
    }

    auto modify = PARSE(ModifyOrderRequest, MODIFY_ORDER_JSON("7", "0", "231222010275930"));
    expect([&] { return api.modifyOrder(modify, ALGO); }, "modify order giving wrong response", {"UDAPI100010"});

    expect([&] { return api.cancelMultiOrder(S(PYTHON_TAG), boost::none, ALGO); },
           "cancel multi giving wrong response", {"UDAPI1109"});
    expect([&] { return api.exitPositions(S(PYTHON_TAG), boost::none, ALGO); },
           "exit position giving wrong response", {"UDAPI1111", "UDAPI1113"});

    auto multi = PARSE_LIST(MultiOrderRequest, MULTI_ORDER_JSON("5"));
    placeCall([&] { return tracked(api.placeMultiOrder(multi, boost::none, ALGO)); },
              "multi_order=>  ", "Exception when calling OrderApi->multi_place_order");

    expect([&] { return api.getOrderStatus(S("240925010636040")); },
           "order details giving wrong response", {"UDAPI100010"});
    expect([&] { return api.cancelOrder(S("231221011081579"), ALGO); },
           "cancel order giving wrong response", {"UDAPI100010"});
    ok([&] { return api.getOrderBook(); },
       "Exception when calling OrderApi->get_order_book", "get order book giving invalid data");
    expect([&] { return api.getOrderDetails(S("240112010371054"), boost::none); },
           "get order details giving wrong response", {"UDAPI100010"});
    ok([&] { return api.getTradeHistory(); },
       "Exception when calling OrderApi->get_trade_history", "get order book giving invalid data");
    ok([&] { return api.getTradesByOrder(S("240112010371054")); },
       "Exception when calling OrderApi->get_trades_by_order", "get order book giving invalid data");
    cleanup();
}

// PortfolioApi block: convert positions, holdings, positions.
void portfolio() {
    PortfolioApi api(c);
    auto convert = PARSE(ConvertPositionRequest, "{\"instrument_token\":\"NSE_EQ|INE528G01035\",\"quantity\":1,"
          "\"new_product\":\"D\",\"old_product\":\"I\",\"transaction_type\":\"BUY\"}");
    expect([&] { return api.convertPositions(convert); }, "convert position giving error", {"UDAPI1035"});

    ok([&] { return api.getHoldings(); }, "Exception when holding api", "get holding giving wrong response");
    ok([&] { return api.getPositions(); }, "Exception when calling position", "get position giving wrong response");
}

// TradeProfitAndLossApi block for FY 2023-24.
void profitAndLoss() {
    TradeProfitAndLossApi api(c);
    const char* exc = "Exception when calling TradeProfitAndLossApi->get_trade_wise_profit_and_loss_data";
    ok([&] { return api.getTradeWiseProfitAndLossMetaData(S("EQ"), S("2324"), S("02-04-2023"), S("20-03-2024")); },
       exc, "get report meta data giving wrong response");
    ok([&] { return api.getTradeWiseProfitAndLossData(S("EQ"), S("2324"), 1, 4, S("02-04-2023"), S("20-03-2024")); },
       exc, "get profit loss report data giving wrong response");
    ok([&] { return api.getProfitAndLossCharges(S("EQ"), S("2324"), S("02-04-2023"), S("20-03-2024")); },
       exc, "get trade charges giving wrong response");
}

// HistoryApi (v2) block.
void history() {
    HistoryApi api(c);
    const char* exc = "Exception when calling HistoryApi->get_historical_candle_data";
    ok([&] { return api.getHistoricalCandleDataRange(S(IDEA_KEY), S("1minute"), S("2023-11-13"), S("2023-11-12")); },
       exc, "historical api not giving success");
    ok([&] { return api.getIntraDayCandleData(S(IDEA_KEY), S("1minute")); },
       exc, "historical intraday api not giving success");
}

// MarketQuoteApi (v2) block; Python passes the key as "symbol".
void marketQuote() {
    MarketQuoteApi api(c);
    const char* exc = "Exception when calling MarketQuoteApi->get_full_market_quote";
    ok([&] { return api.getFullMarketQuote(S(IDEA_KEY), boost::none); },
       exc, "market quotes full api not giving success");
    ok([&] { return api.ltp(S(IDEA_KEY), boost::none); },
       exc, "market quotes ltp api not giving success");
    ok([&] { return api.getMarketQuoteOHLC(S("1d"), S(IDEA_KEY), boost::none); },
       exc, "market quotes ohlc api not giving success");
}

// MarketHolidaysAndTimingsApi block.
void marketTimings() {
    MarketHolidaysAndTimingsApi api(c);
    const char* exc = "Exception when calling MarketHolidaysAndTimingsApi";
    ok([&] { return api.getHolidays(); }, exc, "error in get holidays");
    ok([&] { return api.getHoliday(S("2024-01-22")); }, exc, "error in get holiday on a date");
    ok([&] { return api.getExchangeTimings(S("2024-01-22")); }, exc, "error get exchange timings");
    ok([&] { return api.getMarketStatus(S("NSE")); }, exc, "error get market status");
}

// OrderApiV3 block: GTT orders and v3 place/modify/cancel.
void orderV3() {
    OrderV3Api api(c);
    auto gtt = PARSE(GttPlaceOrderRequest, GTT_JSON("ABOVE", "7"));
    showCall([&] { return tracked(api.placeGTTOrder(gtt, boost::none, ALGO)); },
             " gtt_order => ", "Exception when calling OrderApi->gtt_place_order", true);

    auto tsl = PARSE(GttPlaceOrderRequest, TSL_GTT_JSON);
    showCall([&] { return tracked(api.placeGTTOrder(tsl, boost::none, ALGO)); },
             " tsl gtt_order => ", "Exception when calling OrderApi->place_order", true);

    auto gttModify = PARSE(GttModifyOrderRequest, MISSING_GTT_MODIFY_JSON);
    expect([&] { return api.modifyGTTOrder(gttModify, boost::none, ALGO); }, "modify gtt giving error", {"UDAPI100010"});

    auto gttCancel = PARSE(GttCancelOrderRequest, MISSING_GTT_CANCEL_JSON);
    expect([&] { return api.cancelGTTOrder(gttCancel, boost::none, ALGO); }, "cancel gtt giving error", {"UDAPI100010"});

    // Python's message here really is "get_option_contracts giving error"
    ok([&] { return api.getGttOrderDetails(S("GTT-C25030300128840")); },
       "Exception when calling OrderApi->get_gtt_order_details", "get_option_contracts giving error");

    auto place = PARSE(PlaceOrderV3Request, PLACE_V3_JSON);
    placeCall([&] { return tracked(api.placeOrder(place, ALGO)); },
              "place order v3 => ", "Exception when calling OrderApi->place_orderV3");

    auto modify = PARSE(ModifyOrderRequest, MISSING_V3_MODIFY_JSON);
    expect([&] { return api.modifyOrder(modify, ALGO); }, "modify v3 giving error", {"UDAPI100010"});

    expect([&] { return api.cancelOrder(S(MISSING_V3_CANCEL_ID), ALGO); }, "cancel v3 giving error", {"UDAPI100010"});
    cleanup();
}

// OptionsApi block.
void options() {
    OptionsApi api(c);
    const char* exc = "Exception when calling MarketHolidaysAndTimingsApi";
    ok([&] { return api.getOptionContracts(S(NIFTY_KEY), boost::none); }, exc, "get_option_contracts giving error");
    ok([&] { return api.getPutCallOptionChain(S(NIFTY_KEY), S("2024-03-21")); }, exc,
       "get_put_call_option_chain giving error");
}

// LoginApi.token probe with placeholder credentials; Python's message really is "convert position giving error".
void loginToken() {
    LoginApi api(c);
    expect([&] {
        return api.token(S("{your_auth_code}"), S("{your_client_id}"), S("{your_client_secret}"),
                         S("{your_redirect_url}"), S("grant_type_example"), boost::none);
    }, "convert position giving error", {"UDAPI100069"});
}

// PostTradeApi call.
void postTrade() {
    PostTradeApi api(c);
    std::string start, end;
    lastFinancialYear(todayIst(), start, end);
    ok([&] { return api.getTradesByDateRange(S(start), S(end), 1, 1000, boost::none); },
       "Exception when calling PostTrade api", "error in post trade api");
}

// get_mtf_positions call.
void mtfPositions() {
    PortfolioApi api(c);
    ok([&] { return api.getMtfPositions(); }, "Exception when calling mtf positions", "error in get mtf positions api");
}

// HistoryV3Api block.
void historyV3() {
    HistoryV3Api api(c);
    const char* exc = "Exception when calling historical v3 api";
    ok([&] { return api.getHistoricalCandleData(S(IDEA_KEY), S("minutes"), 1, S("2025-01-02")); },
       exc, "error in get_historical_candle_data api");
    ok([&] { return api.getHistoricalCandleDataRange(S(IDEA_KEY), S("minutes"), 1, S("2025-01-02"), S("2025-01-02")); },
       exc, "error in get_historical_candle_data1 api");
    ok([&] { return api.getIntraDayCandleData(S(IDEA_KEY), S("minutes"), 1); },
       exc, "error in get_intra_day_candle_data api");
}

// MarketQuoteV3Api block; Python reuses the ohlc message for option greeks.
void marketQuoteV3() {
    MarketQuoteV3Api api(c);
    const char* exc = "Exception when calling market quote v3 api";
    ok([&] { return api.getMarketQuoteOHLC(S("I1"), S(IDEA_KEY)); }, exc, "error in get_market_quote_ohlc api");
    ok([&] { return api.getMarketQuoteOptionGreek(S("NSE_FO|38604,NSE_FO|49210")); },
       exc, "error in get_market_quote_ohlc api");
    ok([&] { return api.getLtp(S(IDEA_KEY)); }, exc, "error in get_ltp api");
}

// ExpiredInstrumentApi block.
void expiredInstruments() {
    ExpiredInstrumentApi api(c);
    const char* exc = "Exception when calling expired instrument v3 api";
    ok([&] { return api.getExpiries(S(NIFTY_KEY)); }, exc, "error in get_expiries");
    ok([&] { return api.getExpiredOptionContracts(S(NIFTY_KEY), S("2025-04-30")); },
       exc, "error in get_expired_option_contracts");
    ok([&] { return api.getExpiredFutureContracts(S(NIFTY_KEY), S("2025-04-24")); },
       exc, "error in get_expired_future_contracts");
    ok([&] {
        return api.getExpiredHistoricalCandleData(S("NSE_FO|54452|24-04-2025"), S("1minute"), S("2025-04-24"),
                                                  S("2025-04-24"));
    }, exc, "error in get_expired_historical_candle_data");
}

// "ALGO ID TESTS" block: every order write again, with X-Algo-Name.
void algoName() {
    std::cout << "\n=== Starting Algo ID Tests ===\n";
    std::cout << "\n--- OrderApi (V2) Tests with algo_name ---\n";
    OrderApi api(c);
    OrderV3Api v3(c);

    auto place = PARSE(PlaceOrderRequest, PLACE_ORDER_JSON);
    auto placed = attempt([&] { return tracked(api.placeOrder(place, ALGO)); });
    bool market = inMarketHours();
    checks++;
    if (placed != nullptr && !market) {
        std::cout << "[ok] place_order V2 with algo_name: Called successfully (outside market hours)\n";
    } else if (placed != nullptr && !good(placed)) {
        failMsg("error in place order with algo_name");
    } else if (placed != nullptr) {
        std::cout << "[ok] place_order V2 with algo_name: Success\n";
    } else if (lastStatus == 400 && !market) {
        std::cout << "[ok] place_order V2 with algo_name: Expected exception outside market hours\n";
    } else {
        failCall("exception in place order with algo_name");
    }

    auto modify = PARSE(ModifyOrderRequest, MODIFY_ORDER_JSON("2", "5", "231222010275930"));
    expectAlgo([&] { return api.modifyOrder(modify, ALGO); }, "modify_order V2 with algo_name",
               "modify order with algo_name giving wrong response", {"UDAPI100010"});

    expectAlgo([&] { return api.cancelMultiOrder(S(PYTHON_TAG), boost::none, ALGO); },
               "cancel_multi_order V2 with algo_name", "cancel multi with algo_name giving wrong response",
               {"UDAPI1109"});
    expectAlgo([&] { return api.exitPositions(S(PYTHON_TAG), boost::none, ALGO); },
               "exit_positions V2 with algo_name", "exit position with algo_name giving wrong response",
               {"UDAPI1111", "UDAPI1113"});

    auto multi = PARSE_LIST(MultiOrderRequest, MULTI_ORDER_JSON("4"));
    showCall([&] { return tracked(api.placeMultiOrder(multi, boost::none, ALGO)); },
             "[ok] place_multi_order V2 with algo_name: Success - ",
             "[ok] place_multi_order V2 with algo_name: Exception handled", false);

    expectAlgo([&] { return api.cancelOrder(S("231221011081579"), ALGO); }, "cancel_order V2 with algo_name",
               "cancel order V2 with algo_name giving wrong response", {"UDAPI100010"});

    std::cout << "\n--- OrderApiV3 Tests with algo_name ---\n";

    auto placeV3 = PARSE(PlaceOrderV3Request, PLACE_V3_JSON);
    showCall([&] { return tracked(v3.placeOrder(placeV3, ALGO)); },
             "[ok] place_order V3 with algo_name: Success - ", "[ok] place_order V3 with algo_name: Exception handled",
             false);

    auto modifyV3 = PARSE(ModifyOrderRequest, MISSING_V3_MODIFY_JSON);
    expectAlgo([&] { return v3.modifyOrder(modifyV3, ALGO); }, "modify_order V3 with algo_name",
               "modify V3 with algo_name giving error", {"UDAPI100010"});

    expectAlgo([&] { return v3.cancelOrder(S(MISSING_V3_CANCEL_ID), ALGO); }, "cancel_order V3 with algo_name",
               "cancel V3 with algo_name giving error", {"UDAPI100010"});

    std::cout << "\n--- GTT Tests with algo_name ---\n";

    auto gtt = PARSE(GttPlaceOrderRequest, GTT_JSON("BELOW", "6"));
    showCall([&] { return tracked(v3.placeGTTOrder(gtt, boost::none, ALGO)); },
             "[ok] place_gtt_order with algo_name: Success - ", "[ok] place_gtt_order with algo_name: Exception handled",
             false);

    auto tsl = PARSE(GttPlaceOrderRequest, TSL_GTT_JSON);
    showCall([&] { return tracked(v3.placeGTTOrder(tsl, boost::none, ALGO)); },
             "[ok] place_gtt_order (TSL) with algo_name: Success - ",
             "[ok] place_gtt_order (TSL) with algo_name: Exception handled", false);

    auto gttModify = PARSE(GttModifyOrderRequest, MISSING_GTT_MODIFY_JSON);
    expectAlgo([&] { return v3.modifyGTTOrder(gttModify, boost::none, ALGO); }, "modify_gtt_order with algo_name",
               "modify gtt with algo_name giving error", {"UDAPI100010"});

    auto gttCancel = PARSE(GttCancelOrderRequest, MISSING_GTT_CANCEL_JSON);
    expectAlgo([&] { return v3.cancelGTTOrder(gttCancel, boost::none, ALGO); }, "cancel_gtt_order with algo_name",
               "cancel gtt with algo_name giving error", {"UDAPI100010"});

    cleanup();
    std::cout << "\n=== Algo ID Tests Complete ===\n";
}

// InstrumentsApi.search_instrument block.
void instruments() {
    InstrumentsApi api(c);
    const auto none = boost::none;
    ok([&] { return api.searchInstrument(S("Nifty 50"), none, none, none, none, none, none, none); },
       "Exception when calling InstrumentsApi->search_instrument", "error in search_instrument basic query");
    ok([&] { return api.searchInstrument(S("Reliance"), S("NSE"), none, none, none, none, none, none); },
       "Exception when calling InstrumentsApi->search_instrument with exchange",
       "error in search_instrument with exchange filter");
    ok([&] { return api.searchInstrument(S("TCS"), none, S("EQ"), none, none, none, none, none); },
       "Exception when calling InstrumentsApi->search_instrument with segment",
       "error in search_instrument with segment filter");
    ok([&] { return api.searchInstrument(S("Nifty"), none, none, S("INDEX"), none, none, none, none); },
       "Exception when calling InstrumentsApi->search_instrument with instrument_types",
       "error in search_instrument with instrument type filter");
    ok([&] { return api.searchInstrument(S("HDFC"), none, none, none, none, none, 1, 5); },
       "Exception when calling InstrumentsApi->search_instrument with pagination",
       "error in search_instrument with pagination");
}

// NewsApi block.
void news() {
    NewsApi api(c);
    ok([&] { return api.getNews(S("instrument_keys"), S(IDEA_KEY), boost::none, boost::none); },
       "Exception when calling NewsApi->get_news with instrument_keys", "error in get_news with instrument_keys category");
    ok([&] { return api.getNews(S("positions"), boost::none, boost::none, boost::none); },
       "Exception when calling NewsApi->get_news with positions", "error in get_news with positions category");
    ok([&] { return api.getNews(S("holdings"), boost::none, boost::none, boost::none); },
       "Exception when calling NewsApi->get_news with holdings", "error in get_news with holdings category");
    ok([&] { return api.getNews(S("instrument_keys"), S("NSE_EQ|INE040A01034"), 1, 5); },
       "Exception when calling NewsApi->get_news with pagination", "error in get_news with pagination");
}

// NewsItemData / GetNewsResponse field checks; published_time is epoch millis (2026-04-20T10:00:00Z).
#define NEWS_ITEM_JSON                                                            \
    "{\"heading\":\"Test heading\",\"summary\":\"Test summary\",\"thumbnail\":\"https://example.com/thumb.jpg\"," \
    "\"article_link\":\"https://example.com/article\",\"published_time\":1776679200000}"

void newsModels() {
    MODEL(NewsItemData, NEWS_ITEM_JSON, m.getHeading() == S("Test heading"),
          "error: NewsItemData heading field not set correctly");
    MODEL(NewsItemData, NEWS_ITEM_JSON, m.getSummary() == S("Test summary"),
          "error: NewsItemData summary field not set correctly");
    MODEL(NewsItemData, NEWS_ITEM_JSON, m.getArticleLink() == S("https://example.com/article"),
          "error: NewsItemData article_link field not set correctly");
    // data is a map keyed by instrument, as the API returns it
    MODEL(GetNewsResponse, "{\"status\":\"success\",\"data\":{\"" IDEA_KEY "\":[" NEWS_ITEM_JSON "]}}",
          m.getStatus() == S("success"), "error: GetNewsResponse status field not set correctly");

    // Python only instantiates these two, without a check
    PARSE(NewsResponseMetaData, "{}");
    PARSE(NewsResponsePageData, "{}");
}

// init_token_request_for_indie_user probe with a fake client id.
void indieToken() {
    LoginApi api(c);
    auto body = PARSE(IndieUserTokenRequest, "{\"client_secret\":\"9rmbdvjsb\"}");
    expect([&] { return api.initTokenRequestForIndieUser(S("fd33050-ac87-4ecb-b4e1-4ec994c70c32"), body); },
           "indie token request giving error", {"UDAPI100069"});
}

// MutualFundApi block.
void mutualFunds() {
    MutualFundApi api(c);
    ok([&] { return api.getMutualFundHoldings(); },
       "Exception when calling MutualFundApi->get_mutual_fund_holdings", "error in get_mutual_fund_holdings");
    ok([&] { return api.getMutualFundOrders(boost::none, boost::none, boost::none, boost::none); },
       "Exception when calling MutualFundApi->get_mutual_fund_orders", "error in get_mutual_fund_orders");
    ok([&] { return api.getMutualFundOrders(S("COMPLETED"), S("BUY"), 1, 10); },
       "Exception when calling MutualFundApi->get_mutual_fund_orders (filtered)",
       "error in get_mutual_fund_orders with filters");
    expectOk([&] { return api.getMutualFundOrder(S("MF-ORDER-001")); },
             "get_mutual_fund_order giving wrong error response", "error in get_mutual_fund_order",
             {"UDAPI100010", "UDAPI100050", "UDAPI100500"});
    ok([&] { return api.getMutualFundSips(boost::none, boost::none); },
       "Exception when calling MutualFundApi->get_mutual_fund_sips", "error in get_mutual_fund_sips");
    ok([&] { return api.getMutualFundSips(1, 10); },
       "Exception when calling MutualFundApi->get_mutual_fund_sips (paginated)",
       "error in get_mutual_fund_sips with pagination");
}

// Mutual fund model instantiation checks.
void mutualFundModels() {
    MODEL_NEW(MutualFundHoldingData, "error: MutualFundHoldingData instantiation failed");
    MODEL_NEW(MutualFundMetaData, "error: MutualFundMetaData instantiation failed");
    MODEL_NEW(MutualFundOrderData, "error: MutualFundOrderData instantiation failed");
    MODEL_NEW(MutualFundSipData, "error: MutualFundSipData instantiation failed");
    MODEL_NEW(FamilyMemberData, "error: FamilyMemberData instantiation failed");
    MODEL_NEW(Pagination, "error: Pagination instantiation failed");
    MODEL_NEW(GetMutualFundHoldingsResponse, "error: GetMutualFundHoldingsResponse instantiation failed");
    MODEL_NEW(GetMutualFundOrdersResponse, "error: GetMutualFundOrdersResponse instantiation failed");
    MODEL_NEW(GetMutualFundOrderDetailsResponse, "error: GetMutualFundOrderDetailsResponse instantiation failed");
    MODEL_NEW(GetMutualFundSipsResponse, "error: GetMutualFundSipsResponse instantiation failed");
}

// Pay-in/pay-out history block.
void payments() {
    UserApi api(c);
    ok([&] { return api.getPayinHistory(); },
       "Exception when calling UserApi->get_payin_history", "error in get_payin_history");
    ok([&] { return api.getPayoutHistory(); },
       "Exception when calling UserApi->get_payout_history", "error in get_payout_history");
}

#define PAYMENT_JSON                                                              \
    "{\"amount\":1000.0,\"mode\":\"NEFT\",\"status\":\"SUCCESS\",\"last_updated_at\":\"2026-05-04T10:00:00Z\"," \
    "\"bank_name\":\"Test Bank\",\"transaction_id\":\"TXN123456\",\"total_charges\":0.0,\"charges_category\":\"PAYIN\"}"

// PaymentHistoryData / PaymentHistoryResponse checks.
void paymentModels() {
    MODEL_NEW(PaymentHistoryData, "error: PaymentHistoryData instantiation failed");
    MODEL(PaymentHistoryData, PAYMENT_JSON, m.amountIsSet() && m.getAmount() == 1000.0,
          "error: PaymentHistoryData amount field not set correctly");
    MODEL(PaymentHistoryData, PAYMENT_JSON, m.getMode() == S("NEFT"),
          "error: PaymentHistoryData mode field not set correctly");
    MODEL(PaymentHistoryData, PAYMENT_JSON, m.getTransactionId() == S("TXN123456"),
          "error: PaymentHistoryData transaction_id field not set correctly");
    MODEL_NEW(PaymentHistoryResponse, "error: PaymentHistoryResponse instantiation failed");
    MODEL(PaymentHistoryResponse, "{\"status\":\"success\",\"data\":[" PAYMENT_JSON "]}",
          m.getStatus() == S("success"), "error: PaymentHistoryResponse status field not set correctly");
}

// FundamentalsApi block for Vodafone Idea.
void fundamentals() {
    FundamentalsApi api(c);
    const utility::string_t isin = S("INE669E01016");
    ok([&] { return api.getCompanyProfile(isin); },
       "Exception when calling FundamentalsApi->get_company_profile",
       "FundamentalsApi->get_company_profile not returning success");
    ok([&] { return api.getKeyRatios(isin); },
       "Exception when calling FundamentalsApi->get_key_ratios", "FundamentalsApi->get_key_ratios not returning success");
    ok([&] { return api.getBalanceSheet(isin, boost::none, boost::none); },
       "Exception when calling FundamentalsApi->get_balance_sheet",
       "FundamentalsApi->get_balance_sheet not returning success");
    ok([&] { return api.getIncomeStatement(isin, boost::none, boost::none, boost::none); },
       "Exception when calling FundamentalsApi->get_income_statement",
       "FundamentalsApi->get_income_statement not returning success");
    ok([&] { return api.getCashFlow(isin, boost::none, boost::none); },
       "Exception when calling FundamentalsApi->get_cash_flow", "FundamentalsApi->get_cash_flow not returning success");
    ok([&] { return api.getCompetitors(S(IDEA_KEY)); },
       "Exception when calling FundamentalsApi->get_competitors", "FundamentalsApi->get_competitors not returning success");
    ok([&] { return api.getCorporateActions(isin); },
       "Exception when calling FundamentalsApi->get_corporate_actions",
       "FundamentalsApi->get_corporate_actions not returning success");
    ok([&] { return api.getShareHoldings(isin); },
       "Exception when calling FundamentalsApi->get_share_holdings",
       "FundamentalsApi->get_share_holdings not returning success");
}

// Python's MarketApi analytics: OI, PCR, max pain, FII/DII.
void marketAnalytics() {
    // Fixed dates go stale (success with null data); use today (IST) and the nearest live expiry
    const std::string date = todayIst();
    const std::string expiry = nearestNiftyExpiry(date);
    if (expiry.empty()) {
        failMsg("MarketApi analytics: no upcoming NIFTY expiry from get_option_contracts");
        return;
    }
    MarketApi api(c);
    ok([&] { return api.getOiData(S(NIFTY_KEY), S(expiry), S(date)); },
       "Exception when calling MarketApi->get_oi_data", "MarketApi->get_oi_data not returning success");
    ok([&] { return api.getChangeOiData(S(NIFTY_KEY), S(expiry), S(date), 5); },
       "Exception when calling MarketApi->get_change_oi_data", "MarketApi->get_change_oi_data not returning success");
    ok([&] { return api.getPcrData(S(NIFTY_KEY), S(expiry), S(date), 30); },
       "Exception when calling MarketApi->get_pcr_data", "MarketApi->get_pcr_data not returning success");
    ok([&] { return api.getMaxPainData(S(NIFTY_KEY), S(expiry), S(date), 30); },
       "Exception when calling MarketApi->get_max_pain_data", "MarketApi->get_max_pain_data not returning success");
    ok([&] { return api.getFiiData(S("NSE_EQ|CASH"), S("1D"), boost::none); },
       "Exception when calling MarketApi->get_fii_data", "MarketApi->get_fii_data not returning success");
    ok([&] { return api.getDiiData(S("NSE_EQ|CASH"), S("1D"), boost::none); },
       "Exception when calling MarketApi->get_dii_data", "MarketApi->get_dii_data not returning success");
}

// Fundamentals-market-data model checks.
void fundamentalsModels() {
    MODEL_NEW(AnalyticsResponse, "error: AnalyticsResponse instantiation failed");
    MODEL_STATUS(AnalyticsResponse, "error: AnalyticsResponse status field not set correctly");
    MODEL_NEW(BalanceSheetData, "error: BalanceSheetData instantiation failed");
    MODEL_NEW(BalanceSheetHistoryItem, "error: BalanceSheetHistoryItem instantiation failed");
    MODEL_STATUS(BalanceSheetResponse, "error: BalanceSheetResponse status field not set correctly");
    MODEL_NEW(CashFlowData, "error: CashFlowData instantiation failed");
    MODEL_NEW(CashFlowEntry, "error: CashFlowEntry instantiation failed");
    MODEL_STATUS(CashFlowResponse, "error: CashFlowResponse status field not set correctly");
    MODEL_NEW(CompanyProfileData, "error: CompanyProfileData instantiation failed");
    MODEL_STATUS(CompanyProfileResponse, "error: CompanyProfileResponse status field not set correctly");
    MODEL_NEW(CompetitorData, "error: CompetitorData instantiation failed");
    MODEL_STATUS(CompetitorsResponse, "error: CompetitorsResponse status field not set correctly");
    MODEL_NEW(CorporateActionData, "error: CorporateActionData instantiation failed");
    MODEL_NEW(CorporateActionEventDetail, "error: CorporateActionEventDetail instantiation failed");
    MODEL_STATUS(CorporateActionsResponse, "error: CorporateActionsResponse status field not set correctly");
    MODEL_NEW(FinancialStatementEntry, "error: FinancialStatementEntry instantiation failed");
    MODEL_NEW(HistoryItem, "error: HistoryItem instantiation failed");
    MODEL_NEW(IncomeStatementData, "error: IncomeStatementData instantiation failed");
    MODEL_NEW(IncomeStatementEntry, "error: IncomeStatementEntry instantiation failed");
    MODEL_STATUS(IncomeStatementResponse, "error: IncomeStatementResponse status field not set correctly");
    MODEL_NEW(KeyRatioData, "error: KeyRatioData instantiation failed");
    MODEL_STATUS(KeyRatiosResponse, "error: KeyRatiosResponse status field not set correctly");
    MODEL_NEW(SectorMarketCapAmount, "error: SectorMarketCapAmount instantiation failed");
    MODEL_NEW(ShareHoldingData, "error: ShareHoldingData instantiation failed");
    MODEL_STATUS(ShareHoldingsResponse, "error: ShareHoldingsResponse status field not set correctly");
}

// IpoApi block; apply/cancel blocks funds via UPI and stays off unless RUN_DESTRUCTIVE_IPO_TESTS.
void ipo() {
    IPOApi api(c);
    ok([&] { return api.getIpoListing(S("open"), S("regular"), S("1"), S("20")); },
       "Exception when calling IpoApi->get_ipo_listing", "error in get_ipo_listing API");
    expect([&] { return api.getIpoDetails(S("sample-ipo-slug")); },
           "get_ipo_details giving wrong error response", {"UDAPI100500"});
    ok([&] { return api.getIpoOrders(boost::none, boost::none); },
       "Exception when calling IpoApi->get_ipo_orders", "error in get_ipo_orders API");
    expect([&] { return api.getIpoOrderById(S("sample-ipo-order-id")); },
           "get_ipo_order_by_id giving wrong error response", {"UDAPI1238"});

    if (!RUN_DESTRUCTIVE_IPO_TESTS) {
        return;
    }
    const char* exc = "Exception when calling IpoApi ipo order write ops";
    auto body = PARSE(IpoApplyRequest, "{\"id\":\"sample-ipo-slug\",\"upi\":\"someone@upi\",\"category\":\"IND\","
          "\"bids\":[{\"quantity\":10,\"price\":150.0}]}");
    auto applied = attempt([&] { return api.applyForIpo(body); });
    const utility::string_t orderId =
        (applied && applied->getData() && applied->getData()->orderIdIsSet()) ? applied->getData()->getOrderId()
                                                                              : utility::string_t();
    checkResponse(applied != nullptr, !orderId.empty(), exc, "apply_for_ipo returned no order id");
    if (orderId.empty()) {
        return;
    }
    auto cancelled = attempt([&] { return api.cancelIpoOrder(orderId); });
    checkResponse(cancelled != nullptr, good(cancelled), exc, "error in cancel_ipo_order");
    if (cancelled) {
        std::cout << "ipo apply/cancel cycle: " << to_utf8string(cancelled->getStatus()) << "\n";
    }
}

// Smartlist block (Python's MarketApi).
void smartlist() {
    MarketApi api(c);
    ok([&] { return api.getSmartlistOptions(S("INDEX"), S("TOP_TRADED"), 1, 50); },
       "Exception when calling MarketApi->get_smartlist_options", "error in get_smartlist_options API");
    ok([&] { return api.getSmartlistFutures(S("STOCK"), S("MOST_ACTIVE"), 1, 50); },
       "Exception when calling MarketApi->get_smartlist_futures", "error in get_smartlist_futures API");
    ok([&] { return api.getSmartlistMtf(1, 50); },
       "Exception when calling MarketApi->get_smartlist_mtf", "error in get_smartlist_mtf API");
}

// Payout block; initiate/modify/cancel move real funds and stay off unless RUN_DESTRUCTIVE_PAYOUT_TESTS.
void payout() {
    UserApi api(c);
    ok([&] { return api.getPayoutHistory(); },
       "Exception when calling UserApi->get_payout_history", "error in get_payout_history API");
    ok([&] { return api.getPayoutModes(); },
       "Exception when calling UserApi->get_payout_modes", "error in get_payout_modes API");

    if (!RUN_DESTRUCTIVE_PAYOUT_TESTS) {
        return;
    }
    const char* exc = "Exception when calling UserApi payout write ops";
    auto init = PARSE(InitiatePayoutRequest, "{\"mode\":\"IMPS\",\"amount\":1.0}");
    auto initiated = attempt([&] { return api.initiatePayout(init); });
    const utility::string_t id =
        (initiated && initiated->getData() && initiated->getData()->transactionIdIsSet())
            ? initiated->getData()->getTransactionId()
            : utility::string_t();
    checkResponse(initiated != nullptr, !id.empty(), exc, "initiate_payout returned no transaction id");
    if (id.empty()) {
        return;
    }

    auto modify = PARSE(ModifyPayoutRequest, "{\"amount\":2.0}");
    ok([&] { return api.modifyPayout(id, modify); }, exc, "error in modify_payout");

    auto cancelled = attempt([&] { return api.cancelPayout(id); });
    checkResponse(cancelled != nullptr, good(cancelled), exc, "error in cancel_payout");
    if (cancelled) {
        std::cout << "payout initiate/modify/cancel cycle: " << to_utf8string(cancelled->getStatus()) << "\n";
    }
}

// US Stocks block; estimate and margin place nothing.
void usStocks() {
    USMarketHolidaysAndTimingsApi timings(c);
    ok([&] { return timings.getUsMarketStatus(); },
       "Exception when calling UsMarketHolidaysAndTimingsApi->get_us_market_status", "error in get_us_market_status API");
    ok([&] { return timings.getUsHolidays(); },
       "Exception when calling UsMarketHolidaysAndTimingsApi->get_us_holidays", "error in get_us_holidays API");
    ok([&] { return timings.getUsHoliday(S("2026-11-26")); },
       "Exception when calling UsMarketHolidaysAndTimingsApi->get_us_holiday", "error in get_us_holiday API");
    ok([&] { return timings.getUsExchangeTimings(S("2026-11-27")); },
       "Exception when calling UsMarketHolidaysAndTimingsApi->get_us_exchange_timings",
       "error in get_us_exchange_timings API");
    USStocksFundsApi funds(c);
    ok([&] { return funds.getUsFunds(); }, "Exception when calling UsStocksFundsApi->get_us_funds", "error in get_us_funds API");
    USStocksPortfolioApi portfolio(c);
    ok([&] { return portfolio.getUsHoldings(); },
       "Exception when calling UsStocksPortfolioApi->get_us_holdings", "error in get_us_holdings API");
    USStocksOrderApi orders(c);
    ok([&] { return orders.getUsOrderBook(boost::none); },
       "Exception when calling UsStocksOrderApi->get_us_order_book", "error in get_us_order_book API");
    expect([&] { return orders.getUsOrderDetails(S("sample-us-order-id")); },
           "get_us_order_details giving wrong error response", {"UDAPI100010"});

    auto estimate = PARSE(UsOrderEstimateRequest, US_ESTIMATE_JSON);
    ok([&] { return orders.estimateUsOrder(estimate); },
       "Exception when calling UsStocksOrderApi->estimate_us_order", "error in estimate_us_order API");

    USStocksChargesApi charges(c);
    auto margin = PARSE(UsMarginRequest, "{\"instruments\":[" US_ESTIMATE_JSON "]}");
    ok([&] { return charges.calculateUsMargin(margin); },
       "Exception when calling UsStocksChargesApi->calculate_us_margin", "error in calculate_us_margin API");
}

#define IPO_META_JSON "{\"page\":{\"page_number\":1}}"
#define IPO_LISTING_JSON "{\"symbol\":\"XYZ\",\"status\":\"open\"}"
#define IPO_INVESTOR_JSON "{\"category\":\"IND\",\"description\":\"Individual Investor\"}"
#define IPO_BID_JSON "{\"quantity\":10,\"price\":150.5}"
#define IPO_ORDER_BID_JSON "{\"quantity\":10,\"price\":150.5,\"amount\":1505.0,\"message\":\"accepted\"}"
#define IPO_ORDER_JSON                                                            \
    "{\"id\":\"abc\",\"symbol\":\"XYZ\",\"exchange\":\"NSE\",\"order_id\":\"O1\",\"order_status\":\"COMPLETE\"," \
    "\"category\":\"IND\",\"issue_type\":\"regular\",\"units_allotted\":10,\"bids\":[" IPO_ORDER_BID_JSON "]}"
#define IPO_DETAILS_JSON                                                          \
    "{\"id\":\"abc\",\"symbol\":\"XYZ\",\"lot_size\":10,\"timeline\":{\"listing_date\":\"2026-07-01\"}," \
    "\"registrar_info\":{\"name\":\"Registrar Co\"}}"
#define IPO_CANCEL_JSON "{\"order_id\":\"O1\",\"status\":\"CANCELLED\"}"
#define PAYOUT_JSON "{\"status\":\"SUCCESS\",\"transaction_id\":\"T1\",\"amount\":500.0}"
#define US_BOOK_JSON "{\"order_id\":\"O1\",\"status\":\"open\",\"quantity\":1.5,\"fractionable\":true}"

// IPO, payout and US stocks model checks.
void newModels() {
    MODEL(IpoListingData, IPO_LISTING_JSON, m.getSymbol() == S("XYZ"), "error: IpoListingData fields not set correctly");
    MODEL(IpoMetaData, IPO_META_JSON, m.getPage() && m.getPage()->getPageNumber() == 1,
          "error: IpoMetaData fields not set correctly");
    MODEL(IpoListingResponse, "{\"status\":\"success\",\"data\":[" IPO_LISTING_JSON "],\"meta_data\":" IPO_META_JSON "}",
          m.getStatus() == S("success"), "error: IpoListingResponse status field not set correctly");
    MODEL(IpoTimeline, "{\"listing_date\":\"2026-07-01\"}", m.getListingDate() == S("2026-07-01"),
          "error: IpoTimeline fields not set correctly");
    MODEL(IpoRegistrarInfo, "{\"name\":\"Registrar Co\"}", m.getName() == S("Registrar Co"),
          "error: IpoRegistrarInfo fields not set correctly");
    MODEL(IpoDetailsData, IPO_DETAILS_JSON, m.getLotSize() == 10, "error: IpoDetailsData fields not set correctly");
    MODEL(IpoDetailsResponse, "{\"status\":\"success\",\"data\":" IPO_DETAILS_JSON "}",
          m.getStatus() == S("success"), "error: IpoDetailsResponse status field not set correctly");
    MODEL(IpoInvestorType, IPO_INVESTOR_JSON, m.getCategory() == S("IND"),
          "error: IpoInvestorType fields not set correctly");
    MODEL(IpoDetailsData, "{\"id\":\"abc\",\"investors\":[" IPO_INVESTOR_JSON "]}",
          first(m.getInvestors()) && first(m.getInvestors())->getCategory() == S("IND"),
          "error: IpoDetailsData investors field not set correctly");
    MODEL(IpoListingData, "{\"symbol\":\"XYZ\",\"investors\":[" IPO_INVESTOR_JSON "]}",
          first(m.getInvestors()) && first(m.getInvestors())->getDescription() == S("Individual Investor"),
          "error: IpoListingData investors field not set correctly");
    MODEL(IpoBidRequest, IPO_BID_JSON, m.getQuantity() == 10 && m.getPrice() == 150.5,
          "error: IpoBidRequest fields not set correctly");
    MODEL(IpoApplyRequest,
          "{\"id\":\"sample-ipo-slug\",\"upi\":\"someone@upi\",\"category\":\"IND\",\"bids\":[" IPO_BID_JSON "]}",
          m.getUpi() == S("someone@upi") && m.getBids().size() == 1, "error: IpoApplyRequest fields not set correctly");
    MODEL(IpoApplyData, "{\"order_id\":\"O1\"}", m.getOrderId() == S("O1"), "error: IpoApplyData fields not set correctly");
    MODEL(IpoApplyResponse, "{\"status\":\"success\",\"data\":{\"order_id\":\"O1\"}}",
          m.getStatus() == S("success"), "error: IpoApplyResponse status field not set correctly");
    MODEL(IpoOrderBid, IPO_ORDER_BID_JSON, m.getAmount() == 1505.0, "error: IpoOrderBid fields not set correctly");
    MODEL(IpoOrderData, IPO_ORDER_JSON, m.getOrderId() == S("O1") && m.getUnitsAllotted() == 10,
          "error: IpoOrderData fields not set correctly");
    MODEL(IpoOrderResponse, "{\"status\":\"success\",\"data\":[" IPO_ORDER_JSON "],\"meta_data\":" IPO_META_JSON "}",
          m.getStatus() == S("success"), "error: IpoOrderResponse status field not set correctly");
    MODEL(IpoOrderDetailResponse, "{\"status\":\"success\",\"data\":" IPO_ORDER_JSON "}",
          m.getData() && m.getData()->getSymbol() == S("XYZ"), "error: IpoOrderDetailResponse fields not set correctly");
    MODEL(IpoCancelData, IPO_CANCEL_JSON, m.getStatus() == S("CANCELLED"), "error: IpoCancelData fields not set correctly");
    MODEL(IpoCancelResponse, "{\"status\":\"success\",\"data\":" IPO_CANCEL_JSON "}",
          m.getData() && m.getData()->getOrderId() == S("O1"), "error: IpoCancelResponse fields not set correctly");

    MODEL(InitiatePayoutRequest, "{\"mode\":\"IMPS\",\"amount\":500.0}", m.getAmount() == 500.0,
          "error: InitiatePayoutRequest fields not set correctly");
    MODEL(ModifyPayoutRequest, "{\"amount\":750.0}", m.getAmount() == 750.0,
          "error: ModifyPayoutRequest fields not set correctly");
    MODEL(PayoutDetails, PAYOUT_JSON, m.getTransactionId() == S("T1"), "error: PayoutDetails fields not set correctly");
    MODEL(PayoutDetailsResponse, "{\"status\":\"success\",\"data\":" PAYOUT_JSON "}",
          m.getStatus() == S("success"), "error: PayoutDetailsResponse status field not set correctly");
    // No PayoutModesData model; data is free-form JSON
    MODEL(PayoutModesResponse, "{\"status\":\"success\",\"data\":{}}",
          m.getStatus() == S("success"), "error: PayoutModesResponse status field not set correctly");

    MODEL(UsPlaceOrderRequest, "{\"amount\":25.0,\"validity\":\"DAY\",\"instrument_key\":\"K\",\"transaction_type\":\"BUY\","
          "\"order_type\":\"MARKET\"}", m.getAmount() == 25.0, "error: UsPlaceOrderRequest fields not set correctly");
    MODEL(UsMarginRequest, "{\"instruments\":[{\"quantity\":1.25,\"instrument_key\":\"K\",\"transaction_type\":\"BUY\","
          "\"order_type\":\"MARKET\"}]}",
          first(m.getInstruments()) && first(m.getInstruments())->getQuantity() == 1.25,
          "error: UsMarginRequest fields not set correctly");
    MODEL(UsOrderResponse, "{\"status\":\"success\",\"data\":{\"order_id\":\"O1\"}}",
          m.getData() && m.getData()->getOrderId() == S("O1"), "error: UsOrderResponse fields not set correctly");
    MODEL(UsOrderEstimateResponse, "{\"status\":\"success\",\"data\":{\"total_charges\":1.5,\"estimated_total\":101.5}}",
          m.getData() && m.getData()->getEstimatedTotal() == 101.5,
          "error: UsOrderEstimateResponse fields not set correctly");

    auto book = PARSE(UsOrderBookResponse, "{\"status\":\"success\",\"data\":[" US_BOOK_JSON "]}");
    auto bookDetails = PARSE(UsOrderDetailsResponse, "{\"status\":\"success\",\"data\":" US_BOOK_JSON "}");
    checkModel(book && first(book->getData()) && first(book->getData())->getStatus() == S("open") &&
                   bookDetails && bookDetails->getData() && bookDetails->getData()->getQuantity() == 1.5,
               "error: UsOrderBookResponse/UsOrderDetailsResponse fields not set correctly");

    MODEL(UsMarginResponse, "{\"status\":\"success\",\"data\":{\"margins\":[{\"instrument_key\":\"K\","
          "\"required_margin\":101.2}],\"sufficient\":true}}",
          m.getData() && first(m.getData()->getMargins()) &&
              first(m.getData()->getMargins())->getRequiredMargin() == 101.2,
          "error: UsMarginResponse fields not set correctly");
    MODEL(UsFundsResponse, "{\"status\":\"success\",\"data\":{\"cash\":100.0,\"exchange_rate\":88.5}}",
          m.getData() && m.getData()->getExchangeRate() == 88.5, "error: UsFundsResponse fields not set correctly");
    MODEL(UsHoldingsResponse, "{\"status\":\"success\",\"data\":[{\"instrument_key\":\"K\",\"quantity\":2.5}]}",
          first(m.getData()) && first(m.getData())->getQuantity() == 2.5,
          "error: UsHoldingsResponse fields not set correctly");
    MODEL(GetUsHolidayResponse,
          "{\"status\":\"success\",\"data\":[{\"date\":\"2026-11-26\",\"holiday_type\":\"TRADING_HOLIDAY\"}]}",
          first(m.getData()) && first(m.getData())->getDate() == S("2026-11-26"),
          "error: GetUsHolidayResponse fields not set correctly");
    MODEL(GetUsExchangeTimingResponse,
          "{\"status\":\"success\",\"data\":[{\"exchange\":\"US\",\"start_time\":1,\"end_time\":2}]}",
          first(m.getData()) && first(m.getData())->getEndTime() == 2,
          "error: GetUsExchangeTimingResponse fields not set correctly");
}

// Runs every section in sanity.py order; returns the number of failed checks.
int runSanity() {
    user();
    charge();
    orders();
    portfolio();
    profitAndLoss();
    history();
    marketQuote();
    marketTimings();
    orderV3();
    options();
    loginToken();
    postTrade();
    mtfPositions();
    historyV3();
    marketQuoteV3();
    expiredInstruments();
    algoName();
    instruments();
    news();
    newsModels();
    indieToken();
    mutualFunds();
    mutualFundModels();
    payments();
    paymentModels();
    fundamentals();
    marketAnalytics();
    fundamentalsModels();
    ipo();
    smartlist();
    payout();
    usStocks();
    newModels();
    // No logout: it would invalidate the token for the next run
    std::cout << checks << " checks, " << failed << " failed\n";
    return failed;
}

}  // namespace

int main() {
    const std::string token = data_token::accessToken();
    if (token.empty()) {
        std::cout << "no access token: set UPSTOX_ACCESS_TOKEN, or ACCESS_TOKEN in test/sdk_tests/data_token.h "
                     "(never commit it)\n";
        return 1;
    }
    c = upstox::client(token);
    // UPSTOX_BASE_URL / UPSTOX_ORDER_BASE_URL point the run at another environment
    const std::string base = data_token::envOr("UPSTOX_BASE_URL", "");
    const std::string orderBase = data_token::envOr("UPSTOX_ORDER_BASE_URL", "");
    if (!base.empty() || !orderBase.empty()) {
        auto configuration = std::make_shared<upstox_client::api::ApiConfiguration>(*c->getConfiguration());
        if (!base.empty()) configuration->setBaseUrl(utility::conversions::to_string_t(base));
        configuration->setOrderBaseUrl(utility::conversions::to_string_t(orderBase));
        c->setConfiguration(configuration);
        std::cout << "base URL: " << utility::conversions::to_utf8string(configuration->getBaseUrl())
                  << ", order base URL: " << (orderBase.empty() ? "(default)" : orderBase) << "\n";
    }
    return runSanity() > 0 ? 1 : 0;
}
