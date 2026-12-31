#include "upstox_cpp/upstox.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <locale>
#include <sstream>

#include <cpprest/http_compression.h>

#include "upstox_cpp/ApiException.h"

using upstox_client::api::ApiClient;
using upstox_client::api::ApiConfiguration;
using utility::conversions::to_string_t;

namespace upstox {

namespace {

// The only endpoints the sandbox environment serves.
const char* const SANDBOX_PATHS[] = {
    "/v2/order/place", "/v2/order/modify", "/v2/order/cancel", "/v2/order/multi/place",
    "/v3/order/place", "/v3/order/modify", "/v3/order/cancel",
};

std::shared_ptr<ApiClient> create(const char* basePath, const std::string& accessToken, bool sandbox) {
    auto configuration = std::make_shared<ApiConfiguration>();
    configuration->setBaseUrl(to_string_t(basePath));
    configuration->setSandbox(sandbox);
    if (!accessToken.empty()) {
        configuration->getDefaultHeaders()[to_string_t("Authorization")] = to_string_t("Bearer " + accessToken);
    }
    web::http::client::http_client_config httpConfig;
    // Builds without zlib (e.g. Homebrew's) cannot decode gzip, so ask for it only when it can be decoded
    httpConfig.set_request_compressed_response(web::http::compression::builtin::supported());
    configuration->setHttpConfig(httpConfig);
    return std::make_shared<ApiClient>(configuration);
}

bool isOrderPath(const std::string& path) {
    // US stock orders are served by the main host, not HFT
    if (path.rfind("/v2/us/", 0) == 0) {
        return false;
    }
    for (const char* action : {"/order/place", "/order/modify", "/order/cancel"}) {
        if (path.find(action) != std::string::npos) {
            return true;
        }
    }
    return false;
}

}  // namespace

std::shared_ptr<ApiClient> client(const std::string& accessToken) {
    return create(DEFAULT_BASE_PATH, accessToken, false);
}

std::shared_ptr<ApiClient> sandboxClient(const std::string& accessToken) {
    return create(SANDBOX_BASE_PATH, accessToken, true);
}

utility::string_t basePath(const ApiConfiguration& configuration, const utility::string_t& path) {
    const std::string p = utility::conversions::to_utf8string(path);
    if (configuration.isSandbox()) {
        if (std::find(std::begin(SANDBOX_PATHS), std::end(SANDBOX_PATHS), p) != std::end(SANDBOX_PATHS)) {
            return to_string_t(SANDBOX_BASE_PATH);
        }
        throw upstox_client::api::ApiException(0, to_string_t(p + " is not available in sandbox mode"));
    }
    if (isOrderPath(p)) {
        if (!configuration.getOrderBaseUrl().empty()) {
            return configuration.getOrderBaseUrl();
        }
        // A custom base path (e.g. a proxy or test server) disables HFT routing
        if (configuration.getBaseUrl() == to_string_t(DEFAULT_BASE_PATH)) {
            return to_string_t(ORDER_BASE_PATH);
        }
    }
    return configuration.getBaseUrl();
}

void addSdkHeaders(web::http::http_request& request) {
    request.headers()[to_string_t("X-Upstox-SDK-Language")] = to_string_t("cpp");
    request.headers()[to_string_t("X-Upstox-SDK-Version")] = to_string_t(UPSTOX_SDK_VERSION);
}

std::string formatDouble(double value) {
    if (!std::isfinite(value)) {
        return "null";  // JSON has no NaN or infinity
    }
    // The classic locale keeps '.' as the decimal point whatever the global locale is
    for (int precision = 15; precision < 17; precision++) {
        std::ostringstream out;
        out.imbue(std::locale::classic());
        out << std::setprecision(precision) << value;
        std::istringstream in(out.str());
        in.imbue(std::locale::classic());
        double back = 0;
        if (in >> back && back == value) {
            return out.str();
        }
    }
    std::ostringstream out;
    out.imbue(std::locale::classic());
    out << std::setprecision(17) << value;
    return out.str();
}

std::string serializeJson(const web::json::value& value) {
    switch (value.type()) {
        case web::json::value::Number:
            return value.is_integer() ? utility::conversions::to_utf8string(value.serialize()) : formatDouble(value.as_double());
        case web::json::value::Array: {
            std::string out = "[";
            const auto& items = value.as_array();
            for (auto it = items.cbegin(); it != items.cend(); ++it) {
                out += (it == items.cbegin() ? "" : ",") + serializeJson(*it);
            }
            return out + "]";
        }
        case web::json::value::Object: {
            std::string out = "{";
            bool first = true;
            for (const auto& field : value.as_object()) {
                out += (first ? "" : ",") + utility::conversions::to_utf8string(web::json::value::string(field.first).serialize())
                       + ":" + serializeJson(field.second);
                first = false;
            }
            return out + "}";
        }
        default:
            return utility::conversions::to_utf8string(value.serialize());
    }
}

}  // namespace upstox
