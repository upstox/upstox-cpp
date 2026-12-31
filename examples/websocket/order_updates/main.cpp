// Streams live order updates from the Upstox portfolio stream feed.
#include <chrono>
#include <csignal>
#include <cstdlib>
#include <iostream>
#include <string>
#include <thread>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/feeder/PortfolioDataStreamer.h"

static volatile std::sig_atomic_t stop = 0;

static void onSignal(int) {
    stop = 1;
}

int main() {
    const char* token = std::getenv("UPSTOX_ACCESS_TOKEN");
    if (token == nullptr || *token == '\0') {
        std::cerr << "Set UPSTOX_ACCESS_TOKEN to your Upstox access token" << std::endl;
        return 1;
    }
    auto client = upstox::client(token);

    // Order updates only; set position, holding or GTT to true to receive those too
    upstox::feeder::PortfolioDataStreamer streamer(client, true, false, false, false);
    streamer.onOpen([] { std::cout << "Connection established" << std::endl; })
        .onClose([](int statusCode, const std::string& reason) { std::cerr << "closed: " << statusCode << " " << reason << std::endl; })
        .onError([](const std::string& error) { std::cerr << "error: " << error << std::endl; });
    streamer.onMessage([](const std::string& message) { std::cout << message << std::endl; });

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
