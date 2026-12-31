// Streams live market data from the Upstox V3 market data feed and prints the last traded price of each update.
#include <chrono>
#include <csignal>
#include <cstdlib>
#include <iostream>
#include <string>
#include <thread>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/feeder/MarketDataStreamerV3.h"

namespace proto = com::upstox::marketdatafeederv3udapi::rpc::proto;

static volatile std::sig_atomic_t stop = 0;

static void onSignal(int) {
    stop = 1;
}

// Returns the LTPC block of a feed in any subscription mode, or nullptr.
static const proto::LTPC* feedLtpc(const proto::Feed& feed) {
    switch (feed.FeedUnion_case()) {
    case proto::Feed::kLtpc:
        return &feed.ltpc();
    case proto::Feed::kFirstLevelWithGreeks:
        return &feed.firstlevelwithgreeks().ltpc();
    case proto::Feed::kFullFeed: {
        const proto::FullFeed& full = feed.fullfeed();
        if (full.has_marketff()) {
            return &full.marketff().ltpc();
        }
        if (full.has_indexff()) {
            return &full.indexff().ltpc();
        }
        return nullptr;
    }
    default:
        return nullptr;
    }
}

int main() {
    const char* token = std::getenv("UPSTOX_ACCESS_TOKEN");
    if (token == nullptr || *token == '\0') {
        std::cerr << "Set UPSTOX_ACCESS_TOKEN to your Upstox access token" << std::endl;
        return 1;
    }
    auto client = upstox::client(token);

    upstox::feeder::MarketDataStreamerV3 streamer(client, {"NSE_INDEX|Nifty Bank", "NSE_INDEX|Nifty 50"}, upstox::feeder::Mode::FULL);
    streamer.onOpen([] { std::cout << "Connection established" << std::endl; })
        .onClose([](int statusCode, const std::string& reason) { std::cerr << "closed: " << statusCode << " " << reason << std::endl; })
        .onError([](const std::string& error) { std::cerr << "error: " << error << std::endl; })
        .onReconnecting([](const std::string& message) { std::cerr << "reconnecting: " << message << std::endl; })
        .onAutoReconnectStopped([](const std::string& message) { std::cerr << "auto reconnect stopped: " << message << std::endl; });
    streamer.onMessage([](const upstox::feeder::FeedResponse& response) {
        if (response.type() == proto::market_info) {
            std::cout << "market info update (" << response.marketinfo().segmentstatus_size() << " segments)" << std::endl;
            return;
        }
        for (const auto& entry : response.feeds()) {
            if (const proto::LTPC* ltpc = feedLtpc(entry.second)) {
                std::cout << entry.first << " ltp=" << upstox::formatDouble(ltpc->ltp()) << " ltt=" << ltpc->ltt() << " ltq=" << ltpc->ltq()
                          << " cp=" << upstox::formatDouble(ltpc->cp()) << std::endl;
            }
        }
    });
    streamer.autoReconnect(true, 5, 10);

    if (!streamer.connect()) {
        std::cerr << "connect failed" << std::endl;
        return 1;
    }
    // Stream until Ctrl+C
    std::signal(SIGINT, onSignal);
    while (!stop) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    streamer.disconnect();
    return 0;
}
