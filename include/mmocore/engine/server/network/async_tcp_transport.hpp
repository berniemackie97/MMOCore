#pragma once

#include "mmocore/engine/server/network/config.hpp"
#include "mmocore/engine/server/network/protocol.hpp"
#include "mmocore/engine/server/network/transport.hpp"

#include <atomic>
#include <array>
#include <deque>
#include <mutex>
#include <queue>
#include <thread>
#include <unordered_map>
#include <vector>

#if defined(MMOCORE_ENABLE_ASIO)
#include <asio.hpp>
#endif

namespace mmocore::engine::server::network {

#if defined(MMOCORE_ENABLE_ASIO)

class AsyncTcpTransport final : public NetworkTransport {
public:
    explicit AsyncTcpTransport(NetworkConfig config);
    ~AsyncTcpTransport() override;

    void start() override;
    void update() override;
    void shutdown() override;

    void send(PeerId peer, const NetworkMessage& message) override;

    [[nodiscard]] bool has_event() const override;
    [[nodiscard]] TransportEvent pop_event() override;

private:
    using Tcp = asio::ip::tcp;

    struct Connection : public std::enable_shared_from_this<Connection> {
        Connection(PeerId identifier, Tcp::socket socket);

        PeerId id;
        Tcp::socket socket;
        std::array<std::byte, protocol::kHeaderSize> header_buffer{};
        protocol::FrameHeader pending_header{};
        std::vector<std::byte> payload_buffer{};
        std::deque<std::vector<std::byte>> send_queue{};
        bool write_in_progress{false};
    };

    void start_accept();
    void handle_disconnect(const std::shared_ptr<Connection>& connection, const asio::error_code& ec);
    void begin_read_header(const std::shared_ptr<Connection>& connection);
    void begin_read_payload(const std::shared_ptr<Connection>& connection, protocol::FrameHeader header);
    void enqueue_event(TransportEvent event);
    void do_send(const std::shared_ptr<Connection>& connection, std::vector<std::byte> data);
    void flush_send_queue(const std::shared_ptr<Connection>& connection);

    NetworkConfig config_;
    asio::io_context io_context_;
    Tcp::acceptor acceptor_;
    std::thread io_thread_;
    std::atomic<bool> running_{false};
    std::atomic<PeerId> next_peer_id_{1};

    mutable std::mutex event_mutex_;
    std::queue<TransportEvent> events_;

    mutable std::mutex connections_mutex_;
    std::unordered_map<PeerId, std::shared_ptr<Connection>> connections_;
};

#endif  // MMOCORE_ENABLE_ASIO

}  // namespace mmocore::engine::server::network
