#include "upstox_cpp/feeder/PortfolioDataStreamer.h"

#include "detail.h"
#include "upstox_cpp/api/WebsocketApi.h"
#include "upstox_cpp/model/WebsocketAuthRedirectResponse.h"
#include "upstox_cpp/model/WebsocketAuthRedirectResponseData.h"

namespace upstox {
namespace feeder {

PortfolioDataStreamer::PortfolioDataStreamer(std::shared_ptr<upstox_client::api::ApiClient> apiClient, bool orderUpdate,
                                             bool positionUpdate, bool holdingUpdate, bool gttUpdate)
    : Streamer(std::move(apiClient)), m_UpdateTypes(detail::updateTypes(orderUpdate, positionUpdate, holdingUpdate, gttUpdate)) {}

PortfolioDataStreamer::~PortfolioDataStreamer() {
    // Stop the background thread before the members it calls into are destroyed
    disconnect();
}

PortfolioDataStreamer& PortfolioDataStreamer::onMessage(std::function<void(const std::string&)> callback) {
    std::lock_guard<std::mutex> lock(m_Mutex);
    m_OnMessage = std::move(callback);
    return *this;
}

std::string PortfolioDataStreamer::authorize() {
    boost::optional<utility::string_t> types;
    if (!m_UpdateTypes.empty()) {
        types = utility::conversions::to_string_t(m_UpdateTypes);
    }
    auto response = upstox_client::api::WebsocketApi(m_ApiClient).getPortfolioStreamFeedAuthorize(types).get();
    auto data = response ? response->getData() : nullptr;
    return data ? utility::conversions::to_utf8string(data->getAuthorizedRedirectUri()) : std::string();
}

void PortfolioDataStreamer::handleMessage(const std::string& data, bool) {
    std::function<void(const std::string&)> callback;
    {
        std::lock_guard<std::mutex> lock(m_Mutex);
        callback = m_OnMessage;
    }
    if (callback) {
        callback(data);
    }
}

}  // namespace feeder
}  // namespace upstox
