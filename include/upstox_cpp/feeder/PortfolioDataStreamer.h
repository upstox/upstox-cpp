#ifndef UPSTOX_CPP_FEEDER_PORTFOLIO_DATA_STREAMER_H_
#define UPSTOX_CPP_FEEDER_PORTFOLIO_DATA_STREAMER_H_

#include <functional>
#include <string>

#include "upstox_cpp/feeder/Streamer.h"

namespace upstox {
namespace feeder {

// Streams order, position, holding and GTT order updates as raw JSON text.
class PortfolioDataStreamer : public Streamer {
public:
    // Defaults match the Python SDK: order updates only.
    PortfolioDataStreamer(std::shared_ptr<upstox_client::api::ApiClient> apiClient, bool orderUpdate = true,
                          bool positionUpdate = false, bool holdingUpdate = false, bool gttUpdate = false);
    ~PortfolioDataStreamer() override;

    PortfolioDataStreamer& onMessage(std::function<void(const std::string& message)> callback);

protected:
    std::string authorize() override;
    void handleMessage(const std::string& data, bool binary) override;

private:
    std::string m_UpdateTypes;
    std::function<void(const std::string&)> m_OnMessage;
};

}  // namespace feeder
}  // namespace upstox

#endif  // UPSTOX_CPP_FEEDER_PORTFOLIO_DATA_STREAMER_H_
