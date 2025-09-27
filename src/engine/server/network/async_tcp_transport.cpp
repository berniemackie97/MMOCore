
#include "mmocore/engine/server/network/async_tcp_transport.hpp"

#include "mmocore/engine/core/logger.hpp"

#if defined(MMOCORE_ENABLE_ASIO)

#include <asio/ip/tcp.hpp>

#include <stdexcept>
#include <utility>

namespace mmocore::engine::server::network {

using core::Logger;

AsyncTcpTransport::Connection::Connection(PeerId identifier, Tcp::socket socket)
    : id(identifier), socket(std::move(socket)) {}

AsyncTcpTransport::AsyncTcpTransport(NetworkConfig config)
    : config_(std::move(config)),
      io_context_(),
      acceptor_(io_context_) {}

AsyncTcpTransport::~AsyncTcpTransport() {
    shutdown();
}
void AsyncTcpTransport::start() {
    if (running_) {
        throw std::logic_error("AsyncTcpTransport already started.");
    }

    try {
        asio::ip::tcp::endpoint endpoint(asio::ip::make_address(config_.bind_address), config_.listen_port);

        acceptor_.open(endpoint.protocol());
        acceptor_.set_option(asio::socket_base::reuse_address(true));
        acceptor_.bind(endpoint);
        acceptor_.listen();

        running_ = true;
        io_context_.restart();
        start_accept();

        io_thread_ = std::thread([this]() {
            try {
                io_context_.run();
            } catch (const std::exception& ex) {
                Logger::error(std::string("AsyncTcpTransport IO thread terminated: ") + ex.what());
            }
        });

        Logger::info("AsyncTcpTransport listening on " + config_.bind_address + ":" + std::to_string(config_.listen_port));
    } catch (const std::exception& ex) {
        running_ = false;
        acceptor_.close();
        throw std::runtime_error(std::string("Failed to start AsyncTcpTransport: ") + ex.what());
    }
}

void AsyncTcpTransport::start_accept() {
    auto connection = std::make_shared<Connection>(0, Tcp::socket(io_context_));

    acceptor_.async_accept(connection->socket, [this, connection](const asio::error_code& ec) {
        if (!running_) {
            return;
        }

        if (!ec) {
            connection->id = next_peer_id_.fetch_add(1);

            {
                std::scoped_lock lock(connections_mutex_);
                connections_.emplace(connection->id, connection);
            }

            enqueue_event(TransportEvent{TransportEvent::Type::ClientConnected, connection->id, std::nullopt});
            Logger::info("AsyncTcpTransport accepted connection " + std::to_string(connection->id));

            begin_read_header(connection);
        } else if (ec != asio::error::operation_aborted) {
            Logger::warn("AsyncTcpTransport accept error: " + ec.message());
        }

        if (acceptor_.is_open()) {
            start_accept();
        }
    });
}
void AsyncTcpTransport::begin_read_header(const std::shared_ptr<Connection>& connection) {
    auto self = connection->shared_from_this();
    asio::async_read(connection->socket,
                     asio::buffer(connection->header_buffer),
                     [this, self](const asio::error_code& ec, std::size_t) {
                         if (ec) {
                             handle_disconnect(self, ec);
                             return;
                         }

                         const auto header = protocol::decode_header(self->header_buffer);
                         begin_read_payload(self, header);
                     });
}

void AsyncTcpTransport::begin_read_payload(const std::shared_ptr<Connection>& connection,
                                           protocol::FrameHeader header) {
    connection->pending_header = header;

    if (header.payload_size == 0U) {
        const std::span<const std::byte> empty_span{};
        enqueue_event(TransportEvent{TransportEvent::Type::MessageReceived,
                                     connection->id,
                                     protocol::decode_payload(header.type, empty_span)});
        begin_read_header(connection);
        return;
    }

    connection->payload_buffer.resize(header.payload_size);
    auto self = connection->shared_from_this();
    asio::async_read(connection->socket,
                     asio::buffer(connection->payload_buffer),
                     [this, self](const asio::error_code& ec, std::size_t) {
                         if (ec) {
                             handle_disconnect(self, ec);
                             return;
                         }

                         const auto& payload = self->payload_buffer;
                         NetworkMessage message = protocol::decode_payload(
                             self->pending_header.type,
                             std::span<const std::byte>(payload.data(), payload.size()));

                         enqueue_event(TransportEvent{TransportEvent::Type::MessageReceived,
                                                      self->id,
                                                      std::move(message)});
                         begin_read_header(self);
                     });
}
void AsyncTcpTransport::handle_disconnect(const std::shared_ptr<Connection>& connection,
                                           const asio::error_code& ec) {
    if (ec == asio::error::operation_aborted) {
        return;
    }

    asio::error_code ignore;
    connection->socket.close(ignore);

    bool removed = false;
    {
        std::scoped_lock lock(connections_mutex_);
        removed = connections_.erase(connection->id) > 0;
    }

    if (removed) {
        Logger::info("AsyncTcpTransport closed connection " + std::to_string(connection->id) +
                     (ec ? ": " + ec.message() : ""));
        enqueue_event(TransportEvent{TransportEvent::Type::ClientDisconnected, connection->id, std::nullopt});
    }
}

void AsyncTcpTransport::enqueue_event(TransportEvent event) {
    std::scoped_lock lock(event_mutex_);
    events_.push(std::move(event));
}

void AsyncTcpTransport::do_send(const std::shared_ptr<Connection>& connection, std::vector<std::byte> data) {
    connection->send_queue.push_back(std::move(data));
    if (connection->write_in_progress) {
        return;
    }
    connection->write_in_progress = true;
    flush_send_queue(connection);
}

void AsyncTcpTransport::flush_send_queue(const std::shared_ptr<Connection>& connection) {
    if (connection->send_queue.empty()) {
        connection->write_in_progress = false;
        return;
    }

    auto self = connection->shared_from_this();
    const auto& buffer = connection->send_queue.front();

    asio::async_write(connection->socket,
                      asio::buffer(buffer),
                      [this, self](const asio::error_code& ec, std::size_t) {
                          if (ec) {
                              handle_disconnect(self, ec);
                              return;
                          }

                          if (!self->send_queue.empty()) {
                              self->send_queue.pop_front();
                          }
                          flush_send_queue(self);
                      });
}
void AsyncTcpTransport::send(PeerId peer, const NetworkMessage& message) {
    if (!running_) {
        throw std::logic_error("AsyncTcpTransport cannot send while stopped.");
    }

    std::shared_ptr<Connection> connection;
    {
        std::scoped_lock lock(connections_mutex_);
        auto it = connections_.find(peer);
        if (it == connections_.end()) {
            throw std::runtime_error("Peer not connected: " + std::to_string(peer));
        }
        connection = it->second;
    }

    auto payload = protocol::encode(message);
    asio::post(io_context_, [this, connection, data = std::move(payload)]() mutable {
        do_send(connection, std::move(data));
    });
}

void AsyncTcpTransport::update() {
    if (!running_) {
        throw std::logic_error("AsyncTcpTransport update called while stopped.");
    }
}

void AsyncTcpTransport::shutdown() {
    if (!running_.exchange(false)) {
        return;
    }

    asio::post(io_context_, [this]() {
        asio::error_code ignore;
        if (acceptor_.is_open()) {
            acceptor_.close(ignore);
        }
        for (auto& [_, connection] : connections_) {
            connection->socket.close(ignore);
        }
    });

    io_context_.stop();
    if (io_thread_.joinable()) {
        io_thread_.join();
    }
    io_context_.reset();

    {
        std::scoped_lock lock(connections_mutex_);
        connections_.clear();
    }

    {
        std::scoped_lock lock(event_mutex_);
        std::queue<TransportEvent> empty;
        std::swap(events_, empty);
    }

    Logger::info("AsyncTcpTransport shutdown complete.");
}

bool AsyncTcpTransport::has_event() const {
    std::scoped_lock lock(event_mutex_);
    return !events_.empty();
}

TransportEvent AsyncTcpTransport::pop_event() {
    std::scoped_lock lock(event_mutex_);
    if (events_.empty()) {
        throw std::logic_error("AsyncTcpTransport pop_event called with no pending events.");
    }
    TransportEvent event = std::move(events_.front());
    events_.pop();
    return event;
}

}  // namespace mmocore::engine::server::network

#endif  // MMOCORE_ENABLE_ASIO

