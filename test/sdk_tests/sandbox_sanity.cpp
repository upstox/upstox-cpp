// sandbox_sanity.cpp: port of the C SDK's test/sdk_tests/sandbox_sanity.c (Python's sandbox_sanity.py) against the sandbox.
#include <iostream>
#include <iterator>
#include <memory>
#include <string>
#include <vector>

#include <boost/optional.hpp>
#include <cpprest/json.h>

#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/OrderApi.h"
#include "upstox_cpp/api/OrderV3Api.h"
#include "upstox_cpp/upstox.h"
#include "data_token.h"

using namespace upstox_client::api;
using namespace upstox_client::model;
using utility::conversions::to_string_t;
using utility::conversions::to_utf8string;

namespace {

#define IDEA_KEY "NSE_EQ|INE669E01016"

int checks = 0, failed = 0;
// HTTP status and body of the last failed call.
int lastStatus = 0;
std::string lastBody;

utility::string_t S(const std::string& s) { return to_string_t(s); }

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

// True when the last error body's errors[0].errorCode (or error_code) equals want.
bool hasCode(const std::string& want) {
    try {
        const auto body = web::json::value::parse(S(lastBody));
        if (!body.has_field(S("errors")) || !body.at(S("errors")).is_array() || body.at(S("errors")).size() == 0) {
            return false;
        }
        const auto& first = body.at(S("errors")).at(0);
        const auto key = first.has_string_field(S("errorCode")) ? S("errorCode") : S("error_code");
        return first.has_string_field(key) && to_utf8string(first.at(key).as_string()) == want;
    } catch (const std::exception&) {
        return false;
    }
}

// Prints the response, like Python's print(api_response); an error counts as a failure.
template <typename F>
void show(F f, const std::string& excMsg) {
    auto r = attempt(f);
    checks++;
    if (r != nullptr) {
        std::cout << upstox::serializeJson(r->toJson()) << "\n";
    } else {
        failCall(excMsg);
    }
}

// An expected-error probe: passes on success or on error code.
template <typename F>
void expect(F f, const std::string& msg, const std::string& code) {
    auto r = attempt(f);
    checks++;
    if (r == nullptr && !hasCode(code)) {
        failCall(msg);
    }
}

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

#define PARSE(type, json) parse<type>(#type, json)

// Runs sandbox_sanity.py's calls in order; returns the number of failed checks.
int runSandboxSanity(const std::shared_ptr<ApiClient>& c) {
    OrderApi api(c);
    OrderV3Api v3(c);

    auto place = PARSE(PlaceOrderRequest, "{\"quantity\":1,\"product\":\"D\",\"validity\":\"DAY\",\"price\":12.0,"
          "\"tag\":\"string\",\"instrument_token\":\"NSE_EQ|INE528G01035\",\"order_type\":\"LIMIT\","
          "\"transaction_type\":\"BUY\",\"disclosed_quantity\":0,\"trigger_price\":0.0}");
    show([&] { return api.placeOrder(place, boost::none); }, "exception in place order");

    auto modify = PARSE(ModifyOrderRequest, "{\"quantity\":2,\"validity\":\"DAY\",\"price\":0,"
          "\"order_id\":\"250121112512866\",\"order_type\":\"MARKET\",\"disclosed_quantity\":0,\"trigger_price\":0}");
    expect([&] { return api.modifyOrder(modify, boost::none); }, "modify order giving wrong response", "UDAPI100010");

    std::vector<std::shared_ptr<MultiOrderRequest>> multi;
    const auto legs = web::json::value::parse(S(
        "[{\"quantity\":1,\"product\":\"I\",\"validity\":\"DAY\",\"price\":0,\"tag\":\"kg_python_sdk\",\"slice\":false,"
        "\"instrument_token\":\"" IDEA_KEY "\",\"order_type\":\"MARKET\",\"transaction_type\":\"BUY\","
        "\"disclosed_quantity\":0,\"trigger_price\":0,\"correlation_id\":\"1\"},"
        "{\"quantity\":1,\"product\":\"D\",\"validity\":\"DAY\",\"price\":8.9,\"tag\":\"kg_python_sdk1\",\"slice\":false,"
        "\"instrument_token\":\"" IDEA_KEY "\",\"order_type\":\"LIMIT\",\"transaction_type\":\"BUY\","
        "\"disclosed_quantity\":0,\"trigger_price\":0,\"correlation_id\":\"2\"}]"));
    for (const auto& leg : legs.as_array()) {
        auto m = std::make_shared<MultiOrderRequest>();
        if (m->fromJson(leg)) {
            multi.push_back(m);
        }
    }
    show([&] { return api.placeMultiOrder(multi, boost::none, boost::none); },
         "Exception when calling OrderApi->place_order");

    expect([&] { return api.cancelOrder(S("2501211126016789"), boost::none); },
           "cancel order giving wrong response", "UDAPI100010");

    auto placeV3 = PARSE(PlaceOrderV3Request, "{\"quantity\":1,\"product\":\"D\",\"validity\":\"DAY\",\"price\":9.12,"
          "\"tag\":\"string\",\"instrument_token\":\"" IDEA_KEY "\",\"order_type\":\"LIMIT\",\"transaction_type\":\"BUY\","
          "\"disclosed_quantity\":0,\"trigger_price\":0.0,\"slice\":true}");
    show([&] { return v3.placeOrder(placeV3, boost::none); }, "Exception when calling OrderApi->place_order");

    auto modifyV3 = PARSE(ModifyOrderRequest, "{\"quantity\":3,\"validity\":\"DAY\",\"price\":9.12,"
          "\"order_id\":\"250120010373947\",\"order_type\":\"LIMIT\",\"disclosed_quantity\":0,\"trigger_price\":0}");
    expect([&] { return v3.modifyOrder(modifyV3, boost::none); }, "modify order giving wrong response", "UDAPI100010");

    expect([&] { return v3.cancelOrder(S("25012112309073"), boost::none); },
           "cancel order giving wrong response", "UDAPI100010");

    std::cout << checks << " checks, " << failed << " failed\n";
    return failed;
}

}  // namespace

int main() {
    const std::string token = data_token::sandboxAccessToken();
    if (token.empty()) {
        std::cout << "no sandbox token: set UPSTOX_SANDBOX_ACCESS_TOKEN, or SANDBOX_ACCESS_TOKEN in "
                     "test/sdk_tests/data_token.h (never commit it)\n";
        return 1;
    }
    return runSandboxSanity(upstox::sandboxClient(token)) > 0 ? 1 : 0;
}
