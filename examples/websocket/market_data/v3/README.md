# Market Stream feed websocket client

This C++ program demonstrates how to connect to the Upstox WebSocket API for streaming live market data. It subscribes to a list of instrument keys and prints the last traded price from each decoded protobuf update.

## Getting Started

These instructions will help you build and run the sample v3 websocket client.

### Prerequisites

You need CMake 3.10+, a C++ compiler, cpprestsdk, Boost, OpenSSL and [Protobuf](https://protobuf.dev) (with `protoc`). On macOS:

```sh
brew install cmake cpprestsdk boost openssl protobuf
```

### Protocol Buffers (Protobuf) Classes

The build generates the protobuf classes for the v3 feed from `proto/MarketDataFeedV3.proto` (a copy of the [proto file](https://assets.upstox.com/feed/market-data-feed/v3/MarketDataFeed.proto)) with the `protoc` that matches your installed Protobuf runtime, so you do not need to run `protoc` yourself.

### Configuration

The program reads your Upstox API access token from the `UPSTOX_ACCESS_TOKEN` environment variable.

### Running the Program

Build the examples from the repository root, then run the program:

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH=$(brew --prefix) -DOPENSSL_ROOT_DIR=$(brew --prefix openssl) -DUPSTOX_BUILD_EXAMPLES=ON
cmake --build build
UPSTOX_ACCESS_TOKEN=... ./build/examples/example_websocket_market_data_v3_main
```

Press Ctrl+C to stop streaming.

## Understanding the Code

The program creates an API client with your access token and an `upstox::feeder::MarketDataStreamerV3` for "NSE_INDEX|Nifty Bank" and "NSE_INDEX|Nifty 50" in `full` mode. On connect, the streamer authorizes with the access token, opens the WebSocket and sends the subscription request.

Each message from the server is decoded into an `upstox::feeder::FeedResponse`; the program finds the LTPC block of each feed (whatever the mode) and prints it. If the connection drops, the streamer reconnects (every 5 seconds, up to 10 times) and subscribes again.

## Support

If you encounter any problems or have any questions about this project, feel free to post it on our [Developer Community](https://community.upstox.com/c/developer-api/15).

## Disclaimer

This is a sample program meant for educational purposes. It may require modifications to work with your specific requirements.
