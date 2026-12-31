# WebSocket Feeds

The feeder library (`upstox_cpp/feeder/`, CMake target `upstox_cpp_feeder`) connects to the Upstox WebSocket feeds for live market data and portfolio updates:

1. **Market data streamer V3** (`MarketDataStreamerV3.h`): real-time market updates for the instruments you subscribe to, decoded from protobuf.
2. **Portfolio data streamer** (`PortfolioDataStreamer.h`): real-time order, position, holding and GTT order updates as JSON.

Both streamers authenticate with the access token of the API client you pass in, reconnect automatically after an abnormal disconnect, and replay your market data subscriptions after every reconnect.

The feeder needs [Protobuf](https://protobuf.dev) (with `protoc`) and Boost (it uses Boost.Beast for the WebSocket), e.g. on macOS:

```sh
brew install cmake cpprestsdk boost openssl protobuf
cmake -S . -B build -DCMAKE_PREFIX_PATH=$(brew --prefix) -DOPENSSL_ROOT_DIR=$(brew --prefix openssl) -DUPSTOX_BUILD_EXAMPLES=ON
cmake --build build
```

Runnable samples (read the token from `UPSTOX_ACCESS_TOKEN`):

- [market_data/v3](market_data/v3) streams market data for Nifty 50 and Nifty Bank.
- [order_updates](order_updates) streams order updates.

## Market data streamer V3

```cpp
#include <chrono>
#include <csignal>
#include <iostream>
#include <thread>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/feeder/MarketDataStreamerV3.h"

static volatile std::sig_atomic_t stop = 0;

static void onSignal(int) {
    stop = 1;
}

int main() {
    auto client = upstox::client("{your_access_token}");

    upstox::feeder::MarketDataStreamerV3 streamer(client, {"NSE_INDEX|Nifty 50", "NSE_INDEX|Nifty Bank"}, upstox::feeder::Mode::FULL);
    streamer.onMessage([](const upstox::feeder::FeedResponse& feed) {
        for (const auto& entry : feed.feeds()) {
            std::cout << "update for " << entry.first << std::endl;
        }
    });
    if (streamer.connect()) {
        std::signal(SIGINT, onSignal);
        while (!stop) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
    }
    streamer.disconnect();
    return 0;
}
```

You authenticate with an access token, create the streamer with instrument keys and a mode, and connect. Each update arrives as a `upstox::feeder::FeedResponse` (the protobuf `FeedResponse` class generated from [proto/MarketDataFeedV3.proto](../../proto/MarketDataFeedV3.proto)), valid only during the callback. [market_data/v3/main.cpp](market_data/v3/main.cpp) shows how to read the last traded price from each feed mode.

### Modes

- `upstox::feeder::Mode::LTPC` (`ltpc`): the latest trade only: last traded price, time and quantity, and the previous close.
- `upstox::feeder::Mode::FULL` (`full`): latest trade prices, D5 depth, 1-minute, 30-minute and daily candles, plus additional details.
- `upstox::feeder::Mode::OPTION_GREEKS` (`option_greeks`): option greeks only.
- `upstox::feeder::Mode::FULL_D30` (`full_d30`): full mode data plus 30 market level quotes.

### Methods

1. `MarketDataStreamerV3(client, instrumentKeys, mode)`: creates the streamer; the keys are subscribed in `mode` on connect. Pass `{}` to subscribe later. Throws `std::invalid_argument` for an invalid mode.
2. `onMessage(callback)`: sets the message callback; the lifecycle callbacks are set with `onOpen`, `onClose`, `onError`, `onReconnecting` and `onAutoReconnectStopped`.
3. `connect()`: authorizes on the calling thread and connects on a background thread; returns `false` when authorization fails.
4. `subscribe(instrumentKeys, mode)`: subscribes the keys in the given mode; `false` when not connected.
5. `unsubscribe(instrumentKeys)`: stops updates for the keys.
6. `changeMode(instrumentKeys, mode)`: switches already subscribed keys to another mode.
7. `clearSubscriptions()`: forgets tracked subscriptions so they are not replayed on reconnect.
8. `disconnect()`: closes the connection without reconnecting and waits for the background thread.
9. `autoReconnect(enable, intervalSeconds, retryCount)`: configures auto-reconnect. Defaults: enabled, 1 second, 5 retries.
10. The destructor disconnects if needed.

### Callbacks

Each setter takes a `std::function` and returns the streamer, so the calls can be chained; any may be left unset.

- `onOpen()`: the connection is established (also after each reconnect).
- `onClose(statusCode, reason)`: the connection closed.
- `onError(error)`: a connection, decode or reconnect error occurred.
- `onReconnecting(message)`: a reconnect attempt is starting.
- `onAutoReconnectStopped(message)`: auto-reconnect stopped (retries exhausted, disabled by the client, or the token was rejected).
- `onMessage(feed)` (on the market data streamer): a market update arrived.

Callbacks run on the streamer's background thread, so keep them short and hand heavy work to another thread.

### Subscribe, change mode and unsubscribe

```cpp
#include <chrono>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/feeder/MarketDataStreamerV3.h"

static const std::vector<std::string> keys = {"NSE_EQ|INE020B01018", "NSE_EQ|INE467B01029"};

int main() {
    auto client = upstox::client("{your_access_token}");

    upstox::feeder::MarketDataStreamerV3 streamer(client);
    streamer.onOpen([&streamer] {
        std::cout << "Connected. Subscribing to instrument keys." << std::endl;
        if (!streamer.subscribe(keys, upstox::feeder::Mode::FULL)) {
            std::cout << "subscribe failed" << std::endl;
        }
    });
    streamer.onMessage([](const upstox::feeder::FeedResponse& feed) { std::cout << feed.feeds_size() << " feeds" << std::endl; });
    if (streamer.connect()) {
        std::this_thread::sleep_for(std::chrono::seconds(5));
        std::cout << "Changing subscription mode to ltpc..." << std::endl;
        streamer.changeMode(keys, upstox::feeder::Mode::LTPC);

        std::this_thread::sleep_for(std::chrono::seconds(5));
        std::cout << "Unsubscribing from instrument keys." << std::endl;
        streamer.unsubscribe(keys);
    }
    streamer.disconnect();
    return 0;
}
```

### Auto-reconnect

```cpp
#include <chrono>
#include <iostream>
#include <string>
#include <thread>

#include "upstox_cpp/upstox.h"
#include "upstox_cpp/feeder/MarketDataStreamerV3.h"

int main() {
    auto client = upstox::client("{your_access_token}");

    upstox::feeder::MarketDataStreamerV3 streamer(client, {"NSE_INDEX|Nifty 50"}, upstox::feeder::Mode::LTPC);
    streamer.onReconnecting([](const std::string& message) { std::cout << "reconnecting: " << message << std::endl; })
        .onAutoReconnectStopped([](const std::string& message) { std::cout << message << std::endl; });
    streamer.onMessage([](const upstox::feeder::FeedResponse&) {});

    // Retry every 10 seconds, at most 3 times; use autoReconnect(false) to disable
    streamer.autoReconnect(true, 10, 3);

    if (streamer.connect()) {
        std::this_thread::sleep_for(std::chrono::seconds(60));
    }
    streamer.disconnect();
    return 0;
}
```

## Portfolio data streamer

```cpp
#include <chrono>
#include <csignal>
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
    auto client = upstox::client("{your_access_token}");

    // Order, position, holding and GTT order updates
    upstox::feeder::PortfolioDataStreamer streamer(client, true, true, true, true);
    streamer.onOpen([] { std::cout << "connection opened" << std::endl; });
    streamer.onMessage([](const std::string& message) { std::cout << message << std::endl; });
    if (streamer.connect()) {
        std::signal(SIGINT, onSignal);
        while (!stop) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
    }
    streamer.disconnect();
    return 0;
}
```

`PortfolioDataStreamer(client, orderUpdate, positionUpdate, holdingUpdate, gttUpdate)` selects the update types; the defaults are order updates only. Messages are delivered as raw JSON text, valid only during the callback. `connect`, `disconnect`, `autoReconnect`, the destructor and the lifecycle callbacks behave as for the market data streamer.
