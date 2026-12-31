// Unit tests for the hand-written Upstox hooks: routing, sandbox, headers, request bodies, error bodies and the feeder.
// No network: requests go to an in-process HTTP listener on 127.0.0.1.
#include <iostream>
#include <regex>
#include <string>
#include <thread>

#include <boost/asio.hpp>
#include <zlib.h>

#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/api/ChargeApi.h"
#include "upstox_cpp/api/HistoryV3Api.h"
#include "upstox_cpp/api/MarketQuoteV3Api.h"
#include "upstox_cpp/api/OrderApi.h"
#include "upstox_cpp/api/OrderV3Api.h"
#include "upstox_cpp/api/UserApi.h"
#include "upstox_cpp/upstox.h"

#ifdef UPSTOX_TEST_FEEDER
#include "detail.h"
#include "upstox_cpp/feeder/MarketDataStreamerV3.h"
#endif

using namespace upstox_client::api;
using namespace upstox_client::model;
using tcp = boost::asio::ip::tcp;
using utility::conversions::to_string_t;
using utility::conversions::to_utf8string;

static int failures = 0;

#define CHECK(cond, msg)                                                                     \
    do {                                                                                     \
        if (!(cond)) {                                                                       \
            failures++;                                                                      \
            std::cerr << "FAIL " << __FILE__ << ":" << __LINE__ << ": " << msg << std::endl; \
        }                                                                                    \
    } while (0)

// One-shot HTTP listener: answers the next connection with status and body, recording the raw request.
class Server {
public:
    Server() : m_Acceptor(m_Io, tcp::endpoint(boost::asio::ip::address_v4::loopback(), 0)) {}

    std::string url() const { return "http://127.0.0.1:" + std::to_string(m_Acceptor.local_endpoint().port()); }

    void expect(int status, std::string body, std::string extraHeaders = "") {
        m_Thread = std::thread([this, status, body, extraHeaders] {
            tcp::socket socket(m_Io);
            m_Acceptor.accept(socket);
            boost::asio::streambuf buf;
            boost::system::error_code ec;
            boost::asio::read_until(socket, buf, "\r\n\r\n", ec);
            std::string data(boost::asio::buffers_begin(buf.data()), boost::asio::buffers_end(buf.data()));
            auto end = data.find("\r\n\r\n");
            // cpprestsdk writes headers as "Name:value", without the optional space
            auto cl = data.find("Content-Length:");
            std::size_t want = cl != std::string::npos && cl < end ? std::stoul(data.substr(cl + 15)) : 0;
            if (data.size() < end + 4 + want) {
                boost::asio::read(socket, buf, boost::asio::transfer_exactly(end + 4 + want - data.size()), ec);
                data.assign(boost::asio::buffers_begin(buf.data()), boost::asio::buffers_end(buf.data()));
            }
            // Normalise "Name:value" to "Name: value" so checks read like the other SDKs' tests
            request = std::regex_replace(data.substr(0, end), std::regex("\r\n([A-Za-z-]+):(?! )"), "\r\n$1: ") + data.substr(end);
            std::string reply = "HTTP/1.1 " + std::to_string(status) + " X\r\nContent-Type: application/json\r\nContent-Length: "
                                + std::to_string(body.size()) + "\r\n" + extraHeaders + "Connection: close\r\n\r\n" + body;
            boost::asio::write(socket, boost::asio::buffer(reply), ec);
        });
    }

    void wait() { if (m_Thread.joinable()) m_Thread.join(); }
    ~Server() { wait(); }

    std::string request;

private:
    boost::asio::io_context m_Io;
    tcp::acceptor m_Acceptor;
    std::thread m_Thread;
};

template <class E, class F>
static bool throws(F f) {
    try {
        f();
    } catch (const E&) {
        return true;
    } catch (...) {
    }
    return false;
}

static bool has(const std::string& haystack, const std::string& needle) {
    return haystack.find(needle) != std::string::npos;
}

// A live-style client (token, SDK headers) pointed at the local listener.
static std::shared_ptr<ApiClient> localClient(const Server& server) {
    auto configuration = std::make_shared<ApiConfiguration>(*upstox::client("test-token")->getConfiguration());
    configuration->setBaseUrl(to_string_t(server.url()));
    return std::make_shared<ApiClient>(configuration);
}

static std::string route(const ApiConfiguration& configuration, const std::string& path) {
    return to_utf8string(upstox::basePath(configuration, to_string_t(path)));
}

static void testHftRouting() {
    auto c = upstox::client("t")->getConfiguration();
    CHECK(route(*c, "/v2/order/place") == upstox::ORDER_BASE_PATH, "v2 place should use HFT");
    CHECK(route(*c, "/v3/order/modify") == upstox::ORDER_BASE_PATH, "v3 modify should use HFT");
    CHECK(route(*c, "/v2/order/cancel") == upstox::ORDER_BASE_PATH, "v2 cancel should use HFT");
    // Same path rule as the Python SDK: multi and GTT orders stay on the main host
    CHECK(route(*c, "/v2/order/multi/place") == upstox::DEFAULT_BASE_PATH, "multi place stays on the main host");
    CHECK(route(*c, "/v3/order/gtt/cancel") == upstox::DEFAULT_BASE_PATH, "GTT cancel stays on the main host");
    CHECK(route(*c, "/v2/us/order/place") == upstox::DEFAULT_BASE_PATH, "US orders stay on the main host");
    CHECK(route(*c, "/v2/market-quote/ltp") == upstox::DEFAULT_BASE_PATH, "quotes stay on the main host");
    CHECK(route(*c, "/v2/order/retrieve-all") == upstox::DEFAULT_BASE_PATH, "order reads stay on the main host");
}

static void testCustomBasePathDisablesHft() {
    ApiConfiguration c;
    c.setBaseUrl(to_string_t("https://proxy.example.com"));
    CHECK(route(c, "/v2/order/place") == "https://proxy.example.com", "custom base path should not route to HFT");
}

static void testOrderBaseUrl() {
    ApiConfiguration c;
    c.setBaseUrl(to_string_t("https://api.example.com"));
    c.setOrderBaseUrl(to_string_t("https://orders.example.com"));
    CHECK(route(c, "/v3/order/place") == "https://orders.example.com", "order base URL should serve order calls");
    CHECK(route(c, "/v2/order/retrieve-all") == "https://api.example.com", "non-order calls should use the base URL");
    CHECK(route(c, "/v2/us/order/place") == "https://api.example.com", "US orders should use the base URL");
}

static void testSandbox() {
    auto client = upstox::sandboxClient("t");
    CHECK(route(*client->getConfiguration(), "/v3/order/place") == upstox::SANDBOX_BASE_PATH, "sandbox order goes to the sandbox host");
    CHECK(route(*client->getConfiguration(), "/v2/order/multi/place") == upstox::SANDBOX_BASE_PATH, "sandbox multi order goes to the sandbox host");
    try {
        UserApi(client).getProfile().get();
        CHECK(false, "sandbox should block the profile call");
    } catch (const ApiException& e) {
        CHECK(e.error_code().value() == 0, "sandbox block should use code 0, got " << e.error_code().value());
    }
}

static void testHeadersAndProfile() {
    Server s;
    s.expect(200, R"({"status":"success","data":{"user_name":"Test User","email":"a@b.c"}})");
    auto r = UserApi(localClient(s)).getProfile().get();
    s.wait();
    CHECK(has(s.request, "GET /v2/user/profile "), "path: " << s.request);
    CHECK(has(s.request, "Authorization: Bearer test-token\r\n"), "missing bearer token");
    CHECK(has(s.request, "X-Upstox-SDK-Language: cpp\r\n"), "missing SDK language header");
    CHECK(has(s.request, "X-Upstox-SDK-Version: " UPSTOX_SDK_VERSION "\r\n"), "missing SDK version header");
    CHECK(has(s.request, "User-Agent: upstox-cpp/" UPSTOX_SDK_VERSION "\r\n"), "missing User-Agent");
    CHECK(r && r->getData() && to_utf8string(r->getData()->getUserName()) == "Test User", "profile not parsed");
}

static void testAlgoNameHeader() {
    Server s;
    s.expect(200, R"({"status":"success","data":{"order_id":"123"}})");
    OrderApi(localClient(s)).cancelOrder(to_string_t("123"), to_string_t("my-algo")).get();
    s.wait();
    CHECK(has(s.request, "DELETE /v2/order/cancel?order_id=123 "), "path: " << s.request);
    CHECK(has(s.request, "X-Algo-Name: my-algo\r\n"), "missing X-Algo-Name");
}

static void testSnakeCaseBodyAndDoublePrices() {
    Server s;
    auto req = std::make_shared<PlaceOrderV3Request>();
    req->fromJson(web::json::value::parse(to_string_t(
        R"({"quantity":1,"product":"D","validity":"DAY","price":2345.65,"instrument_token":"NSE_EQ|INE669E01016",)"
        R"("order_type":"LIMIT","transaction_type":"BUY","disclosed_quantity":0,"trigger_price":0,"is_amo":false,)"
        R"("slice":false,"market_protection":2.5})")));
    CHECK(req->getPrice() == 2345.65, "price should round-trip exactly as a double");
    s.expect(200, R"({"status":"success","data":{"order_ids":["1"]}})");
    auto r = OrderV3Api(localClient(s)).placeOrder(req, boost::none).get();
    s.wait();
    CHECK(has(s.request, "POST /v3/order/place "), "path: " << s.request);
    CHECK(has(s.request, R"("instrument_token":"NSE_EQ|INE669E01016")"), "body: " << s.request);
    // Exact, not cpprestsdk's 2345.6500000000001
    CHECK(has(s.request, R"("price":2345.65,)") || has(s.request, R"("price":2345.65})"), "body: " << s.request);
    CHECK(has(s.request, R"("market_protection":2.5,)") || has(s.request, R"("market_protection":2.5})"), "body: " << s.request);
    CHECK(!has(s.request, "X-Algo-Name"), "X-Algo-Name sent although not set");
    CHECK(r != nullptr, "response not parsed");
}

// gzip-compresses text, as the API does when asked.
static std::string gzip(const std::string& text) {
    z_stream stream{};
    deflateInit2(&stream, Z_BEST_COMPRESSION, Z_DEFLATED, 16 + MAX_WBITS, 8, Z_DEFAULT_STRATEGY);
    std::string out(deflateBound(&stream, text.size()) + 32, '\0');
    stream.next_in = reinterpret_cast<Bytef*>(const_cast<char*>(text.data()));
    stream.avail_in = static_cast<uInt>(text.size());
    stream.next_out = reinterpret_cast<Bytef*>(&out[0]);
    stream.avail_out = static_cast<uInt>(out.size());
    deflate(&stream, Z_FINISH);
    out.resize(stream.total_out);
    deflateEnd(&stream);
    return out;
}

static void testGzipResponse() {
    Server s;
    s.expect(200, gzip(R"({"status":"success","data":{"user_name":"Gzip User","email":"g@example.com"}})"),
             "Content-Encoding: gzip\r\n");
    auto r = UserApi(localClient(s)).getProfile().get();
    s.wait();
    CHECK(has(s.request, "Accept-Encoding: ") && has(s.request, "gzip"), "gzip not requested: " << s.request);
    CHECK(r->getData() && to_utf8string(r->getData()->getUserName()) == "Gzip User", "gzip body not decoded");

    // A body that claims gzip but is not must fail rather than hand garbage to the JSON parser
    Server bad;
    bad.expect(200, "not gzip", "Content-Encoding: gzip\r\n");
    CHECK(throws<std::exception>([&] { UserApi(localClient(bad)).getProfile().get(); }), "corrupt gzip should throw");
}

static void testErrorBodyKept() {
    Server s;
    const std::string err = R"({"status":"error","errors":[{"error_code":"UDAPI100050","message":"Invalid token"}]})";
    s.expect(401, err);
    try {
        UserApi(localClient(s)).getProfile().get();
        CHECK(false, "401 should throw");
    } catch (const ApiException& e) {
        std::string body(std::istreambuf_iterator<char>(*e.getContent()), {});
        CHECK(e.error_code().value() == 401, "code: " << e.error_code().value());
        CHECK(body == err, "error body not kept: " << body);
    }
}

static void testMapResponseParsed() {
    Server s;
    s.expect(200, R"({"status":"success","data":{"NSE_EQ:INFY":{"last_price":1523.45,"instrument_token":"NSE_EQ|INE009A01021"}}})");
    auto r = MarketQuoteV3Api(localClient(s)).getLtp(to_string_t("NSE_EQ|INE009A01021")).get();
    s.wait();
    auto data = r ? r->getData() : decltype(r->getData()){};
    CHECK(data.size() == 1, "map should hold one entry");
    if (data.size() == 1) {
        CHECK(to_utf8string(data.begin()->first) == "NSE_EQ:INFY", "map key: " << to_utf8string(data.begin()->first));
        CHECK(data.begin()->second && data.begin()->second->getLastPrice() == 1523.45, "map value not parsed");
        std::string json = to_utf8string(r->toJson().serialize());
        CHECK(has(json, R"("NSE_EQ:INFY":{)") && has(json, R"("last_price":1523.45)"), "map not serialised: " << json);
    }
}

static void testCandlesParsed() {
    Server s;
    s.expect(200, R"({"status":"success","data":{"candles":[)"
                  R"(["2026-11-30T15:29:00+05:30",79.47,79.5,79.4,79.45,13342425,0],)"
                  R"(["2026-11-30T15:28:00+05:30",77.42,77.6,77.4,77.5,1200,0]]}})");
    auto r = HistoryV3Api(localClient(s)).getIntraDayCandleData(to_string_t("NSE_EQ|INE848E01016"), to_string_t("minutes"), 1).get();
    s.wait();
    auto candles = r && r->getData() ? r->getData()->getCandles() : decltype(r->getData()->getCandles()){};
    CHECK(candles.size() == 2, "two candles expected, got " << candles.size());
    if (candles.size() == 2) {
        CHECK(candles[0].size() == 7, "candle should have 7 fields");
        CHECK(to_utf8string(candles[0][0]->toJson().as_string()) == "2026-11-30T15:29:00+05:30", "candle timestamp");
        CHECK(candles[0][4]->toJson().as_double() == 79.45, "candle close");
        std::string json = upstox::serializeJson(r->toJson());
        CHECK(has(json, R"("candles":[["2026-11-30T15:29:00+05:30",79.47,79.5,79.4,79.45,13342425,0],)"), "candles not serialised: " << json);
    }
}

static void testDoubleFormatting() {
    CHECK(upstox::formatDouble(2345.65) == "2345.65", upstox::formatDouble(2345.65));
    CHECK(upstox::formatDouble(0.1) == "0.1", upstox::formatDouble(0.1));
    CHECK(upstox::formatDouble(0.05) == "0.05", upstox::formatDouble(0.05));
    CHECK(upstox::formatDouble(1e-7) == "1e-07", upstox::formatDouble(1e-7));
    CHECK(std::stod(upstox::formatDouble(1.0 / 3)) == 1.0 / 3, "1/3 should round-trip");
    try {
        // A comma-decimal global locale must not leak into requests
        std::locale::global(std::locale("de_DE.UTF-8"));
        CHECK(upstox::formatDouble(2345.65) == "2345.65", "locale leaked: " << upstox::formatDouble(2345.65));
        std::locale::global(std::locale::classic());
    } catch (const std::runtime_error&) {
        // de_DE not installed: nothing to check
    }
    Server s;
    s.expect(200, R"({"status":"success","data":{}})");
    ChargeApi(localClient(s)).getBrokerage(to_string_t("NSE_EQ|INE669E01016"), 1, to_string_t("D"), to_string_t("BUY"), 2345.65).get();
    s.wait();
    CHECK(has(s.request, "price=2345.65 ") || has(s.request, "price=2345.65&"), "query price: " << s.request.substr(0, s.request.find("\r\n")));
}

static void testArrayBodySentBare() {
    Server s;
    std::vector<std::shared_ptr<MultiOrderRequest>> orders;
    for (int i = 1; i <= 2; i++) {
        auto order = std::make_shared<MultiOrderRequest>();
        order->fromJson(web::json::value::parse(to_string_t(
            R"({"correlation_id":")" + std::to_string(i) + R"(","quantity":1,"product":"D","validity":"DAY","price":0,)"
            R"("instrument_token":"NSE_EQ|INE669E01016","order_type":"MARKET","transaction_type":"BUY",)"
            R"("disclosed_quantity":0,"trigger_price":0,"is_amo":false,"slice":false})")));
        orders.push_back(order);
    }
    s.expect(200, R"({"status":"success","data":[]})");
    OrderApi(localClient(s)).placeMultiOrder(orders, boost::none, boost::none).get();
    s.wait();
    auto body = s.request.substr(s.request.find("\r\n\r\n") + 4);
    CHECK(body.rfind("[{", 0) == 0, "body should be a bare array: " << body);
    CHECK(has(body, R"("correlation_id":"1")") && has(body, R"("correlation_id":"2")"), "orders missing: " << body);
}

#ifdef UPSTOX_TEST_FEEDER
using namespace upstox::feeder;

static void testFeederHelpers() {
    CHECK(detail::modeIndex("ltpc") == 0 && detail::modeIndex("full_d30") == 3, "known modes");
    CHECK(detail::modeIndex("bogus") == -1, "unknown mode");
    auto req = web::json::value::parse(to_string_t(detail::buildRequest("sub", {"NSE_INDEX|Nifty 50", "NSE_EQ|INE002A01018"}, "full")));
    CHECK(req.at(to_string_t("method")).as_string() == to_string_t("sub"), "method");
    CHECK(req.at(to_string_t("guid")).as_string().size() == 36, "guid should be a UUID");
    CHECK(req.at(to_string_t("data")).at(to_string_t("mode")).as_string() == to_string_t("full"), "mode");
    CHECK(req.at(to_string_t("data")).at(to_string_t("instrumentKeys")).size() == 2, "instrument keys");
    auto unsub = web::json::value::parse(to_string_t(detail::buildRequest("unsub", {"NSE_EQ|INE002A01018"}, "")));
    CHECK(!unsub.at(to_string_t("data")).has_field(to_string_t("mode")), "unsub has no mode");
    CHECK(detail::updateTypes(true, true, true, true) == "order,holding,position,gtt_order", "update types order");
    CHECK(detail::updateTypes(true, false, false, false) == "order", "order only");
    CHECK(detail::updateTypes(false, false, false, false).empty(), "no update types");
    CHECK(detail::shouldReconnect(true, false, 1006), "abnormal close reconnects");
    CHECK(!detail::shouldReconnect(true, false, 1000), "normal close does not reconnect");
    CHECK(!detail::shouldReconnect(true, true, 1006), "user disconnect does not reconnect");
    CHECK(!detail::shouldReconnect(false, false, 1006), "disabled auto-reconnect");
    CHECK(detail::reconnectMessage(2, 5) == "Auto reconnect attempt 2/5", "reconnect message");
}

// Exposes the protected hooks to the tests without connecting.
class TestStreamer : public MarketDataStreamerV3 {
public:
    using MarketDataStreamerV3::MarketDataStreamerV3;
    using MarketDataStreamerV3::handleMessage;
};

static void testFeedDecoded() {
    CHECK(throws<std::invalid_argument>([] { MarketDataStreamerV3(upstox::client("t"), {}, "bogus"); }), "bad mode should throw");
    TestStreamer streamer(upstox::client("t"), {"NSE_INDEX|Nifty 50"}, Mode::FULL);
    std::string error;
    double ltp = 0;
    streamer.onMessage([&](const FeedResponse& feed) { ltp = feed.feeds().at("NSE_INDEX|Nifty 50").ltpc().ltp(); });
    streamer.onError([&](const std::string& e) { error = e; });
    FeedResponse feed;
    (*feed.mutable_feeds())["NSE_INDEX|Nifty 50"].mutable_ltpc()->set_ltp(26123.45);
    streamer.handleMessage(feed.SerializeAsString(), true);
    CHECK(ltp == 26123.45, "feed not decoded: " << ltp);
    streamer.handleMessage("\xff\xff\xff", true);
    CHECK(error == "Failed to decode market data feed message", "decode error: " << error);
    CHECK(!streamer.subscribe({"NSE_EQ|INE002A01018"}, Mode::LTPC), "subscribe needs an open connection");
}
#endif

int main() {
    testHftRouting();
    testCustomBasePathDisablesHft();
    testOrderBaseUrl();
    testSandbox();
    testHeadersAndProfile();
    testAlgoNameHeader();
    testSnakeCaseBodyAndDoublePrices();
    testErrorBodyKept();
    testGzipResponse();
    testMapResponseParsed();
    testCandlesParsed();
    testArrayBodySentBare();
    testDoubleFormatting();
#ifdef UPSTOX_TEST_FEEDER
    testFeederHelpers();
    testFeedDecoded();
#endif
    if (failures) {
        std::cerr << failures << " check(s) failed" << std::endl;
        return 1;
    }
    std::cout << "all upstox_test checks passed" << std::endl;
    return 0;
}
