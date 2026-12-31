#ifndef UPSTOX_CPP_FEEDER_MARKET_DATA_STREAMER_V3_H_
#define UPSTOX_CPP_FEEDER_MARKET_DATA_STREAMER_V3_H_

#include <array>
#include <functional>
#include <set>
#include <string>
#include <vector>

#include "MarketDataFeedV3.pb.h"
#include "upstox_cpp/feeder/Streamer.h"

namespace upstox {
namespace feeder {

// Decoded market data feed message (generated from MarketDataFeedV3.proto).
using FeedResponse = com::upstox::marketdatafeederv3udapi::rpc::proto::FeedResponse;

// Subscription modes, as in the Python SDK's MarketDataStreamerV3.Mode.
namespace Mode {
constexpr const char* LTPC = "ltpc";
constexpr const char* FULL = "full";
constexpr const char* OPTION_GREEKS = "option_greeks";
constexpr const char* FULL_D30 = "full_d30";
}  // namespace Mode

// Streams the V3 market data feed; subscriptions are tracked and resent after a reconnect.
class MarketDataStreamerV3 : public Streamer {
public:
    // Throws std::invalid_argument for an unknown mode.
    MarketDataStreamerV3(std::shared_ptr<upstox_client::api::ApiClient> apiClient,
                         const std::vector<std::string>& instrumentKeys = {}, const std::string& mode = Mode::LTPC);
    ~MarketDataStreamerV3() override;

    MarketDataStreamerV3& onMessage(std::function<void(const FeedResponse& feed)> callback);

    // Subscription changes on an open connection; false when not open or the mode is invalid.
    bool subscribe(const std::vector<std::string>& instrumentKeys, const std::string& mode);
    bool unsubscribe(const std::vector<std::string>& instrumentKeys);
    bool changeMode(const std::vector<std::string>& instrumentKeys, const std::string& mode);

    // Forgets the tracked subscriptions so a reconnect does not resubscribe them; sends nothing to the server.
    void clearSubscriptions();

protected:
    std::string authorize() override;
    void handleOpen() override;
    void handleMessage(const std::string& data, bool binary) override;

private:
    static constexpr std::size_t MODE_COUNT = 4;
    std::array<std::vector<std::string>, MODE_COUNT> m_Subscriptions;  // per mode, in insertion order
    std::function<void(const FeedResponse&)> m_OnMessage;

    bool validMode(const std::string& mode);
    void track(const std::vector<std::string>& instrumentKeys, std::size_t mode);
    void untrack(const std::vector<std::string>& instrumentKeys);
};

}  // namespace feeder
}  // namespace upstox

#endif  // UPSTOX_CPP_FEEDER_MARKET_DATA_STREAMER_V3_H_
