#include "upstox_cpp/feeder/MarketDataStreamerV3.h"

#include <algorithm>
#include <stdexcept>

#include "detail.h"
#include "upstox_cpp/api/WebsocketApi.h"
#include "upstox_cpp/model/WebsocketAuthRedirectResponse.h"
#include "upstox_cpp/model/WebsocketAuthRedirectResponseData.h"

namespace upstox {
namespace feeder {

namespace {
const char* const MODES[] = {Mode::LTPC, Mode::FULL, Mode::OPTION_GREEKS, Mode::FULL_D30};
}

MarketDataStreamerV3::MarketDataStreamerV3(std::shared_ptr<upstox_client::api::ApiClient> apiClient,
                                           const std::vector<std::string>& instrumentKeys, const std::string& mode)
    : Streamer(std::move(apiClient)) {
    int index = detail::modeIndex(mode);
    if (index < 0) {
        throw std::invalid_argument("Invalid mode provided " + mode);
    }
    track(instrumentKeys, static_cast<std::size_t>(index));
}

MarketDataStreamerV3::~MarketDataStreamerV3() {
    // Stop the background thread before the members it calls into are destroyed
    disconnect();
}

MarketDataStreamerV3& MarketDataStreamerV3::onMessage(std::function<void(const FeedResponse&)> callback) {
    std::lock_guard<std::mutex> lock(m_Mutex);
    m_OnMessage = std::move(callback);
    return *this;
}

bool MarketDataStreamerV3::validMode(const std::string& mode) {
    if (detail::modeIndex(mode) >= 0) {
        return true;
    }
    emitError("Invalid mode provided " + mode);
    return false;
}

void MarketDataStreamerV3::track(const std::vector<std::string>& instrumentKeys, std::size_t mode) {
    std::lock_guard<std::mutex> lock(m_Mutex);
    auto& keys = m_Subscriptions[mode];
    for (const auto& key : instrumentKeys) {
        if (std::find(keys.begin(), keys.end(), key) == keys.end()) {
            keys.push_back(key);
        }
    }
}

void MarketDataStreamerV3::untrack(const std::vector<std::string>& instrumentKeys) {
    std::lock_guard<std::mutex> lock(m_Mutex);
    for (auto& keys : m_Subscriptions) {
        keys.erase(std::remove_if(keys.begin(), keys.end(), [&](const std::string& k) {
            return std::find(instrumentKeys.begin(), instrumentKeys.end(), k) != instrumentKeys.end();
        }), keys.end());
    }
}

bool MarketDataStreamerV3::subscribe(const std::vector<std::string>& instrumentKeys, const std::string& mode) {
    if (!validMode(mode) || !sendBinary(detail::buildRequest("sub", instrumentKeys, mode))) {
        return false;
    }
    track(instrumentKeys, static_cast<std::size_t>(detail::modeIndex(mode)));
    return true;
}

bool MarketDataStreamerV3::unsubscribe(const std::vector<std::string>& instrumentKeys) {
    if (!sendBinary(detail::buildRequest("unsub", instrumentKeys, ""))) {
        return false;
    }
    untrack(instrumentKeys);
    return true;
}

bool MarketDataStreamerV3::changeMode(const std::vector<std::string>& instrumentKeys, const std::string& mode) {
    if (!validMode(mode) || !sendBinary(detail::buildRequest("change_mode", instrumentKeys, mode))) {
        return false;
    }
    untrack(instrumentKeys);
    track(instrumentKeys, static_cast<std::size_t>(detail::modeIndex(mode)));
    return true;
}

void MarketDataStreamerV3::clearSubscriptions() {
    std::lock_guard<std::mutex> lock(m_Mutex);
    for (auto& keys : m_Subscriptions) {
        keys.clear();
    }
}

std::string MarketDataStreamerV3::authorize() {
    auto response = upstox_client::api::WebsocketApi(m_ApiClient).getMarketDataFeedAuthorizeV3().get();
    auto data = response ? response->getData() : nullptr;
    return data ? utility::conversions::to_utf8string(data->getAuthorizedRedirectUri()) : std::string();
}

void MarketDataStreamerV3::handleOpen() {
    // Subscribe every tracked key on (re)open, like subscribe_to_initial_keys
    std::array<std::vector<std::string>, MODE_COUNT> subscriptions;
    {
        std::lock_guard<std::mutex> lock(m_Mutex);
        subscriptions = m_Subscriptions;
    }
    for (std::size_t i = 0; i < MODE_COUNT; i++) {
        if (!subscriptions[i].empty()) {
            sendBinary(detail::buildRequest("sub", subscriptions[i], MODES[i]));
        }
    }
}

void MarketDataStreamerV3::handleMessage(const std::string& data, bool) {
    FeedResponse feed;
    if (!feed.ParseFromString(data)) {
        emitError("Failed to decode market data feed message");
        return;
    }
    std::function<void(const FeedResponse&)> callback;
    {
        std::lock_guard<std::mutex> lock(m_Mutex);
        callback = m_OnMessage;
    }
    if (callback) {
        callback(feed);
    }
}

}  // namespace feeder
}  // namespace upstox
