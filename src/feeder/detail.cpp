#include "detail.h"

#include <boost/uuid/random_generator.hpp>
#include <boost/uuid/uuid_io.hpp>
#include <cpprest/json.h>

using utility::conversions::to_string_t;
using utility::conversions::to_utf8string;

namespace upstox {
namespace feeder {
namespace detail {

int modeIndex(const std::string& mode) {
    static const char* const modes[] = {"ltpc", "full", "option_greeks", "full_d30"};
    for (int i = 0; i < 4; i++) {
        if (mode == modes[i]) {
            return i;
        }
    }
    return -1;
}

std::string buildRequest(const std::string& method, const std::vector<std::string>& instrumentKeys, const std::string& mode) {
    std::vector<web::json::value> keys;
    for (const auto& key : instrumentKeys) {
        keys.push_back(web::json::value::string(to_string_t(key)));
    }
    web::json::value data = web::json::value::object();
    data[to_string_t("instrumentKeys")] = web::json::value::array(keys);
    if (!mode.empty()) {
        data[to_string_t("mode")] = web::json::value::string(to_string_t(mode));
    }
    web::json::value request = web::json::value::object();
    // A random version 4 UUID, like Python's uuid.uuid4()
    request[to_string_t("guid")] = web::json::value::string(to_string_t(boost::uuids::to_string(boost::uuids::random_generator()())));
    request[to_string_t("method")] = web::json::value::string(to_string_t(method));
    request[to_string_t("data")] = data;
    return to_utf8string(request.serialize());
}

std::string updateTypes(bool orderUpdate, bool positionUpdate, bool holdingUpdate, bool gttUpdate) {
    std::string out;
    // Same order as portfolio_data_feeder.py; the query builder escapes the commas
    for (auto type : {std::make_pair(orderUpdate, "order"), std::make_pair(holdingUpdate, "holding"),
                      std::make_pair(positionUpdate, "position"), std::make_pair(gttUpdate, "gtt_order")}) {
        if (type.first) {
            out += (out.empty() ? "" : ",") + std::string(type.second);
        }
    }
    return out;
}

bool shouldReconnect(bool enableAutoReconnect, bool userDisconnect, int statusCode) {
    return enableAutoReconnect && !userDisconnect && statusCode != CLOSE_NORMAL;
}

std::string reconnectMessage(int attempt, int retryCount) {
    return "Auto reconnect attempt " + std::to_string(attempt) + "/" + std::to_string(retryCount);
}

}  // namespace detail
}  // namespace feeder
}  // namespace upstox
