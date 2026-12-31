#ifndef UPSTOX_CPP_FEEDER_DETAIL_H_
#define UPSTOX_CPP_FEEDER_DETAIL_H_

// Private to the feeder: pure helpers the unit tests check.

#include <string>
#include <vector>

namespace upstox {
namespace feeder {
namespace detail {

constexpr int CLOSE_NORMAL = 1000;
constexpr int CLOSE_NO_STATUS = 1005;
constexpr int CLOSE_ABNORMAL = 1006;

// Index of a market data mode (ltpc, full, option_greeks, full_d30), or -1.
int modeIndex(const std::string& mode);

// The market data request JSON the feed expects, sent as a binary frame; an empty mode is omitted.
std::string buildRequest(const std::string& method, const std::vector<std::string>& instrumentKeys, const std::string& mode);

// Portfolio update_types in the Python SDK's order (order, holding, position, gtt_order), comma-separated.
std::string updateTypes(bool orderUpdate, bool positionUpdate, bool holdingUpdate, bool gttUpdate);

// Whether a close starts auto-reconnect, as in streamer.py's handle_close.
bool shouldReconnect(bool enableAutoReconnect, bool userDisconnect, int statusCode);

// "Auto reconnect attempt n/N".
std::string reconnectMessage(int attempt, int retryCount);

}  // namespace detail
}  // namespace feeder
}  // namespace upstox

#endif  // UPSTOX_CPP_FEEDER_DETAIL_H_
