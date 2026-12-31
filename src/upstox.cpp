#include "upstox_cpp/upstox.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <locale>
#include <sstream>

#include <cpprest/http_compression.h>
#include <zlib.h>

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
    // Builds without built-in compression (e.g. Homebrew's) ask for gzip in addSdkHeaders and decodeResponse inflates it
    httpConfig.set_request_compressed_response(web::http::compression::builtin::supported());
    configuration->setHttpConfig(httpConfig);
    return std::make_shared<ApiClient>(configuration);
}

// Inflates a gzip body; throws web::http::http_exception when it is not valid gzip.
std::string gunzip(const std::vector<unsigned char>& body) {
    z_stream stream{};
    // 16 + MAX_WBITS: expect a gzip header
    if (inflateInit2(&stream, 16 + MAX_WBITS) != Z_OK) {
        throw web::http::http_exception("gzip decompressor could not be initialised");
    }
    stream.next_in = const_cast<Bytef*>(body.data());
    stream.avail_in = static_cast<uInt>(body.size());
    std::string out;
    char buffer[65536];
    int state = Z_OK;
    while (state == Z_OK) {
        stream.next_out = reinterpret_cast<Bytef*>(buffer);
        stream.avail_out = sizeof(buffer);
        state = inflate(&stream, Z_NO_FLUSH);
        out.append(buffer, sizeof(buffer) - stream.avail_out);
        if (state == Z_BUF_ERROR && stream.avail_in == 0) break;  // truncated input
    }
    inflateEnd(&stream);
    if (state != Z_STREAM_END) {
        throw web::http::http_exception("gzip response could not be decompressed (zlib error " + std::to_string(state) + ")");
    }
    return out;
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
    // Builds with built-in compression ask through http_client_config; for the rest decodeResponse inflates gzip
    if (!web::http::compression::builtin::supported()) {
        request.headers()[web::http::header_names::accept_encoding] = to_string_t("gzip");
    }
}

pplx::task<web::http::http_response> decodeResponse(web::http::http_response response) {
    const auto& headers = response.headers();
    auto encoding = headers.find(web::http::header_names::content_encoding);
    if (web::http::compression::builtin::supported() || encoding == headers.end() ||
        utility::conversions::to_utf8string(encoding->second).find("gzip") == std::string::npos) {
        return pplx::task_from_result(response);
    }
    return response.extract_vector().then([response](std::vector<unsigned char> body) mutable {
        const std::string contentType = utility::conversions::to_utf8string(response.headers().content_type());
        response.headers().remove(web::http::header_names::content_encoding);
        response.set_body(gunzip(body), contentType.empty() ? "application/json" : contentType);
        return response;
    });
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
