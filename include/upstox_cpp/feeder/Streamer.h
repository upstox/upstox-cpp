#ifndef UPSTOX_CPP_FEEDER_STREAMER_H_
#define UPSTOX_CPP_FEEDER_STREAMER_H_

#include <functional>
#include <memory>
#include <mutex>
#include <string>

#include "upstox_cpp/ApiClient.h"

namespace upstox {
namespace feeder {

// WebSocket connection, lifecycle callbacks and auto-reconnect shared by the market data and portfolio streamers.
// Callbacks run on the streamer's background thread; they may call any method, including disconnect().
class Streamer {
public:
    Streamer(const Streamer&) = delete;
    Streamer& operator=(const Streamer&) = delete;
    virtual ~Streamer();

    Streamer& onOpen(std::function<void()> callback);
    Streamer& onClose(std::function<void(int statusCode, const std::string& reason)> callback);
    Streamer& onError(std::function<void(const std::string& error)> callback);
    Streamer& onReconnecting(std::function<void(const std::string& message)> callback);
    Streamer& onAutoReconnectStopped(std::function<void(const std::string& message)> callback);

    // Authorizes on the calling thread, then connects on a background thread; false when authorization fails.
    bool connect();

    // Closes the connection without reconnecting and waits for the background thread.
    void disconnect();

    // Reconnects after an abnormal close, retryCount times intervalSeconds apart (default: on, 1 s, 5 tries).
    void autoReconnect(bool enable, int intervalSeconds = 1, int retryCount = 5);

    // True while the WebSocket is open.
    bool isConnected() const;

protected:
    explicit Streamer(std::shared_ptr<upstox_client::api::ApiClient> apiClient);

    // Returns the authorized wss URL; throws ApiException when the API refuses.
    virtual std::string authorize() = 0;
    // Runs on the background thread each time the socket opens, before onOpen.
    virtual void handleOpen() {}
    // Delivers one complete message on the background thread.
    virtual void handleMessage(const std::string& data, bool binary) = 0;

    // Queues one binary frame; false when the socket is not open.
    bool sendBinary(std::string data);
    void emitError(const std::string& error);

    std::shared_ptr<upstox_client::api::ApiClient> m_ApiClient;
    // Guards the derived streamers' state (callbacks, subscriptions).
    mutable std::mutex m_Mutex;

private:
    struct Impl;
    friend struct Impl;
    std::unique_ptr<Impl> m_Impl;
};

}  // namespace feeder
}  // namespace upstox

#endif  // UPSTOX_CPP_FEEDER_STREAMER_H_
