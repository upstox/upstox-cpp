#include "upstox_cpp/feeder/Streamer.h"

#include <chrono>
#include <deque>
#include <thread>

#include <boost/asio/connect.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <boost/asio/ssl.hpp>
#include <boost/asio/steady_timer.hpp>
#include <boost/beast/core.hpp>
#include <boost/beast/ssl.hpp>
#include <boost/beast/websocket.hpp>
#include <boost/beast/websocket/ssl.hpp>
#include <cpprest/base_uri.h>

#include "detail.h"
#include "upstox_cpp/ApiException.h"
#include "upstox_cpp/upstox.h"

namespace beast = boost::beast;
namespace websocket = boost::beast::websocket;
namespace net = boost::asio;
namespace ssl = boost::asio::ssl;
using tcp = boost::asio::ip::tcp;
using utility::conversions::to_utf8string;

namespace upstox {
namespace feeder {

namespace {

constexpr std::chrono::seconds CONNECT_TIMEOUT{30};

// A TLS client context trusting the system CA store (OpenSSL also honours SSL_CERT_FILE).
ssl::context& trustSystemRoots(ssl::context& tls) {
    tls.set_default_verify_paths();
    return tls;
}

// One WebSocket connection; in-flight handlers keep it alive after a newer one replaces it.
struct Connection {
    ssl::context tls{ssl::context::tls_client};
    websocket::stream<beast::ssl_stream<beast::tcp_stream>> ws;
    beast::flat_buffer buffer;
    websocket::response_type response;
    std::deque<std::string> outbox;
    bool writing = false;
    std::string host, port, target;

    explicit Connection(net::io_context& ioc) : ws(ioc.get_executor(), trustSystemRoots(tls)) {}
};

}  // namespace

struct Streamer::Impl {
    Streamer& owner;
    net::io_context ioc;
    std::thread thread;

    // Guarded by mutex
    std::mutex mutex;
    std::function<void()> onOpen;
    std::function<void(int, const std::string&)> onClose;
    std::function<void(const std::string&)> onError, onReconnecting, onAutoReconnectStopped;
    bool running = false;
    bool stop = false;
    bool open = false;
    bool enableAutoReconnect = true;
    int interval = 1;
    int retryCount = 5;
    int reconnectAttempts = 0;
    std::shared_ptr<Connection> current;

    // Background thread only
    bool reconnecting = false;
    tcp::resolver resolver{ioc};
    net::steady_timer timer{ioc};

    explicit Impl(Streamer& s) : owner(s) {}

    template <class F>
    F snapshot(const F& callback) {
        std::lock_guard<std::mutex> lock(mutex);
        return callback;
    }
    void emitOpen() { if (auto f = snapshot(onOpen)) f(); }
    void emitClose(int status, const std::string& reason) { if (auto f = snapshot(onClose)) f(status, reason); }
    void emitError(const std::string& error) { if (auto f = snapshot(onError)) f(error); }
    void emitReconnecting(const std::string& m) { if (auto f = snapshot(onReconnecting)) f(m); }
    void emitStopped(const std::string& m) { if (auto f = snapshot(onAutoReconnectStopped)) f(m); }

    bool onBackgroundThread() const { return thread.get_id() == std::this_thread::get_id(); }

    // Runs the feed's authorize hook, reporting a failure through onError; *unauthorized is set on HTTP 401.
    std::string authorize(bool* unauthorized) {
        try {
            return owner.authorize();
        } catch (const upstox_client::api::ApiException& e) {
            int code = e.error_code().value();
            std::string body;
            if (e.getContent()) {
                body.assign(std::istreambuf_iterator<char>(*e.getContent()), {});
            }
            *unauthorized = code == 401;
            emitError("WebSocket authorization failed (HTTP " + std::to_string(code) + (code == 401 ? " Unauthorized" : "") + ")"
                      + (body.empty() ? "" : ": " + body));
        } catch (const std::exception& e) {
            emitError(std::string("WebSocket authorization failed: ") + e.what());
        }
        return {};
    }

    // Starts one connection attempt to url (authorizing first when empty).
    void attempt(std::string url) {
        bool unauthorized = false;
        if (url.empty()) {
            url = authorize(&unauthorized);
        }
        if (url.empty()) {
            finished(false, detail::CLOSE_ABNORMAL, "", unauthorized);
            return;
        }
        auto conn = std::make_shared<Connection>(ioc);
        web::uri uri(utility::conversions::to_string_t(url));
        conn->host = to_utf8string(uri.host());
        conn->port = uri.port() > 0 ? std::to_string(uri.port()) : "443";
        conn->target = to_utf8string(uri.resource().to_string());
        {
            std::lock_guard<std::mutex> lock(mutex);
            current = conn;
        }
        resolver.async_resolve(conn->host, conn->port, [this, conn](beast::error_code ec, tcp::resolver::results_type results) {
            if (ec) {
                return failed(conn, ec, false);
            }
            beast::get_lowest_layer(conn->ws).expires_after(CONNECT_TIMEOUT);
            beast::get_lowest_layer(conn->ws).async_connect(results, [this, conn](beast::error_code ec, tcp::endpoint) {
                if (ec) {
                    return failed(conn, ec, false);
                }
                if (!SSL_set_tlsext_host_name(conn->ws.next_layer().native_handle(), conn->host.c_str())) {
                    return failed(conn, beast::error_code(static_cast<int>(::ERR_get_error()), net::error::get_ssl_category()), false);
                }
                conn->ws.next_layer().set_verify_mode(ssl::verify_peer);
                conn->ws.next_layer().set_verify_callback(ssl::host_name_verification(conn->host));
                conn->ws.next_layer().async_handshake(ssl::stream_base::client, [this, conn](beast::error_code ec) {
                    if (ec) {
                        return failed(conn, ec, false);
                    }
                    handshake(conn);
                });
            });
        });
    }

    void handshake(const std::shared_ptr<Connection>& conn) {
        beast::get_lowest_layer(conn->ws).expires_never();
        conn->ws.set_option(websocket::stream_base::timeout::suggested(beast::role_type::client));
        auto headers = owner.m_ApiClient->getConfiguration()->getDefaultHeaders();
        conn->ws.set_option(websocket::stream_base::decorator([headers](websocket::request_type& req) {
            for (const auto& h : headers) {
                req.set(to_utf8string(h.first), to_utf8string(h.second));
            }
            req.set(beast::http::field::user_agent, USER_AGENT);
            req.set("X-Upstox-SDK-Language", "cpp");
            req.set("X-Upstox-SDK-Version", UPSTOX_SDK_VERSION);
        }));
        conn->ws.async_handshake(conn->response, conn->host, conn->target, [this, conn](beast::error_code ec) {
            if (ec) {
                return failed(conn, ec, conn->response.result_int() == 401);
            }
            {
                std::lock_guard<std::mutex> lock(mutex);
                if (stop) {
                    // Like the other SDKs, a disconnect during the handshake ends quietly
                    current.reset();
                    return;
                }
                open = true;
                reconnectAttempts = 0;
            }
            reconnecting = false;
            conn->ws.binary(true);
            owner.handleOpen();
            emitOpen();
            read(conn);
        });
    }

    void failed(const std::shared_ptr<Connection>& conn, beast::error_code ec, bool unauthorized) {
        unsigned status = conn->response.result_int();
        bool stopping;
        {
            std::lock_guard<std::mutex> lock(mutex);
            stopping = stop;
        }
        if (!stopping) {
            emitError("WebSocket connect failed: " + ec.message()
                      + (status ? " (HTTP " + std::to_string(status) + (status == 401 ? " Unauthorized)" : ")") : ""));
        }
        finished(false, detail::CLOSE_ABNORMAL, "", unauthorized);
    }

    void read(const std::shared_ptr<Connection>& conn) {
        conn->ws.async_read(conn->buffer, [this, conn](beast::error_code ec, std::size_t) {
            if (!ec) {
                std::string data = beast::buffers_to_string(conn->buffer.data());
                conn->buffer.consume(conn->buffer.size());
                owner.handleMessage(data, conn->ws.got_binary());
                return read(conn);
            }
            int status = detail::CLOSE_ABNORMAL;
            std::string reason;
            bool stopping;
            {
                std::lock_guard<std::mutex> lock(mutex);
                stopping = stop;
                open = false;
            }
            if (ec == websocket::error::closed) {
                status = conn->ws.reason().code ? static_cast<int>(conn->ws.reason().code) : detail::CLOSE_NO_STATUS;
                reason = conn->ws.reason().reason.c_str();
            } else if (!stopping) {
                reason = ec.message();
                emitError(reason);
            }
            finished(true, status, reason, false);
        });
    }

    void write(const std::shared_ptr<Connection>& conn) {
        conn->writing = true;
        conn->ws.async_write(net::buffer(conn->outbox.front()), [this, conn](beast::error_code ec, std::size_t) {
            conn->outbox.pop_front();
            if (ec || conn->outbox.empty()) {
                // A failed write also fails the pending read, which reports it
                conn->writing = false;
                return;
            }
            write(conn);
        });
    }

    // After a connection ends or an attempt fails: report the close and reconnect as streamer.py does.
    void finished(bool opened, int status, const std::string& reason, bool unauthorized) {
        bool stopping, enable;
        int retries, wait, attempts;
        {
            std::lock_guard<std::mutex> lock(mutex);
            current.reset();
            open = false;
            stopping = stop;
            enable = enableAutoReconnect;
            retries = retryCount;
            wait = interval;
            attempts = reconnectAttempts;
        }
        // Like streamer.py, close is not reported for failed reconnect attempts
        if (opened || !reconnecting) {
            emitClose(stopping ? detail::CLOSE_NORMAL : status, reason);
        }
        if (stopping || unauthorized) {
            return;
        }
        if (!reconnecting && !detail::shouldReconnect(enable, stopping, status)) {
            return;
        }
        if (attempts >= retries) {
            emitStopped("retryCount of " + std::to_string(retries) + " exhausted.");
            return;
        }
        if (!enable) {
            return;
        }
        if (!reconnecting) {
            return reconnect();
        }
        timer.expires_after(std::chrono::seconds(wait));
        timer.async_wait([this](beast::error_code ec) {
            std::lock_guard<std::mutex> lock(mutex);
            if (ec || stop) {
                return;
            }
            net::post(ioc, [this] { reconnect(); });
        });
    }

    void reconnect() {
        int attempts, retries;
        {
            std::lock_guard<std::mutex> lock(mutex);
            attempts = ++reconnectAttempts;
            retries = retryCount;
        }
        reconnecting = true;
        emitReconnecting(detail::reconnectMessage(attempts, retries));
        attempt("");
    }

    // Asks the background thread to close the socket or abandon the attempt in progress.
    void requestStop() {
        net::post(ioc, [this] {
            timer.cancel();
            resolver.cancel();
            std::shared_ptr<Connection> conn;
            bool isOpen;
            {
                std::lock_guard<std::mutex> lock(mutex);
                conn = current;
                isOpen = open;
            }
            if (!conn) {
                return;
            }
            if (isOpen) {
                conn->ws.async_close(websocket::close_code::normal, [](beast::error_code) {});
            } else {
                beast::error_code ignored;
                beast::get_lowest_layer(conn->ws).socket().close(ignored);
            }
        });
    }
};

Streamer::Streamer(std::shared_ptr<upstox_client::api::ApiClient> apiClient)
    : m_ApiClient(std::move(apiClient)), m_Impl(new Impl(*this)) {}

Streamer::~Streamer() {
    disconnect();
}

Streamer& Streamer::onOpen(std::function<void()> callback) {
    std::lock_guard<std::mutex> lock(m_Impl->mutex);
    m_Impl->onOpen = std::move(callback);
    return *this;
}

Streamer& Streamer::onClose(std::function<void(int, const std::string&)> callback) {
    std::lock_guard<std::mutex> lock(m_Impl->mutex);
    m_Impl->onClose = std::move(callback);
    return *this;
}

Streamer& Streamer::onError(std::function<void(const std::string&)> callback) {
    std::lock_guard<std::mutex> lock(m_Impl->mutex);
    m_Impl->onError = std::move(callback);
    return *this;
}

Streamer& Streamer::onReconnecting(std::function<void(const std::string&)> callback) {
    std::lock_guard<std::mutex> lock(m_Impl->mutex);
    m_Impl->onReconnecting = std::move(callback);
    return *this;
}

Streamer& Streamer::onAutoReconnectStopped(std::function<void(const std::string&)> callback) {
    std::lock_guard<std::mutex> lock(m_Impl->mutex);
    m_Impl->onAutoReconnectStopped = std::move(callback);
    return *this;
}

bool Streamer::connect() {
    {
        std::lock_guard<std::mutex> lock(m_Impl->mutex);
        if (m_Impl->running) {
            return true;
        }
    }
    if (m_Impl->thread.joinable() && !m_Impl->onBackgroundThread()) {
        m_Impl->thread.join();
    }
    bool unauthorized = false;
    std::string url = m_Impl->authorize(&unauthorized);
    if (url.empty()) {
        return false;
    }
    {
        std::lock_guard<std::mutex> lock(m_Impl->mutex);
        m_Impl->stop = false;
        m_Impl->reconnectAttempts = 0;
        m_Impl->running = true;
    }
    m_Impl->reconnecting = false;
    m_Impl->ioc.restart();
    net::post(m_Impl->ioc, [this, url] { m_Impl->attempt(url); });
    m_Impl->thread = std::thread([this] {
        m_Impl->ioc.run();
        std::lock_guard<std::mutex> lock(m_Impl->mutex);
        m_Impl->running = false;
    });
    return true;
}

void Streamer::disconnect() {
    {
        std::lock_guard<std::mutex> lock(m_Impl->mutex);
        m_Impl->stop = true;
    }
    m_Impl->requestStop();
    // A callback calling disconnect cannot join its own thread; the next connect or the destructor joins it
    if (m_Impl->thread.joinable() && !m_Impl->onBackgroundThread()) {
        m_Impl->thread.join();
    }
}

void Streamer::autoReconnect(bool enable, int intervalSeconds, int retryCount) {
    {
        std::lock_guard<std::mutex> lock(m_Impl->mutex);
        m_Impl->enableAutoReconnect = enable;
        m_Impl->interval = intervalSeconds < 0 ? 0 : intervalSeconds;
        m_Impl->retryCount = retryCount;
    }
    if (!enable) {
        m_Impl->emitStopped("Disabled by client.");
    }
}

bool Streamer::isConnected() const {
    std::lock_guard<std::mutex> lock(m_Impl->mutex);
    return m_Impl->open;
}

bool Streamer::sendBinary(std::string data) {
    std::shared_ptr<Connection> conn;
    {
        std::lock_guard<std::mutex> lock(m_Impl->mutex);
        if (!m_Impl->open || !m_Impl->current) {
            return false;
        }
        conn = m_Impl->current;
    }
    net::post(m_Impl->ioc, [this, conn, data = std::move(data)]() mutable {
        conn->outbox.push_back(std::move(data));
        if (!conn->writing) {
            m_Impl->write(conn);
        }
    });
    return true;
}

void Streamer::emitError(const std::string& error) {
    m_Impl->emitError(error);
}

}  // namespace feeder
}  // namespace upstox
