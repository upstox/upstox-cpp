#ifndef UPSTOX_CPP_UPSTOX_H_
#define UPSTOX_CPP_UPSTOX_H_

#include <memory>
#include <string>

#include <cpprest/http_msg.h>

#include "upstox_cpp/ApiClient.h"
#include "upstox_cpp/ApiConfiguration.h"

// Version of this SDK, sent with every request.
#define UPSTOX_SDK_VERSION "1.0.0"

namespace upstox {

constexpr const char* DEFAULT_BASE_PATH = "https://api.upstox.com";
constexpr const char* ORDER_BASE_PATH = "https://api-hft.upstox.com";
constexpr const char* SANDBOX_BASE_PATH = "https://api-sandbox.upstox.com";
constexpr const char* USER_AGENT = "upstox-cpp/" UPSTOX_SDK_VERSION;

// Returns a client for the live API that sends accessToken as a Bearer token.
std::shared_ptr<upstox_client::api::ApiClient> client(const std::string& accessToken);

// Returns a client that sends every call to the Upstox sandbox.
std::shared_ptr<upstox_client::api::ApiClient> sandboxClient(const std::string& accessToken);

// Picks the base path for a call; throws ApiException (code 0) when sandbox mode does not serve the path.
utility::string_t basePath(const upstox_client::api::ApiConfiguration& configuration, const utility::string_t& path);

// Adds the SDK identification headers, and asks for gzip when cpprestsdk has no built-in compression.
void addSdkHeaders(web::http::http_request& request);

// Inflates a gzip response body when cpprestsdk cannot (no built-in compression); other responses pass through.
pplx::task<web::http::http_response> decodeResponse(web::http::http_response response);

// Shortest text that reads back as the same double (2345.65, not cpprestsdk's 2345.6500000000001).
std::string formatDouble(double value);

// Serialises JSON like web::json::value::serialize(), but with formatDouble for non-integer numbers.
std::string serializeJson(const web::json::value& value);

}  // namespace upstox

#endif  // UPSTOX_CPP_UPSTOX_H_
