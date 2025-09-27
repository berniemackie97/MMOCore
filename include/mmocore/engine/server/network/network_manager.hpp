#pragma once

#include "mmocore/engine/core/logger.hpp"
#include "mmocore/engine/server/network/message.hpp"
#include "mmocore/engine/server/network/transport.hpp"

#include <memory>
#include <unordered_map>

namespace mmocore::engine::server::network {

struct NetworkConfig {
    std::uint16_t listen_port{7777};
    std::string bind_address{"0.0.0.0"};
};

/**
 * @brief Callback interface implemented by gameplay layers interested in network events.
 */
class NetworkEventListener {
public:
    virtual ~NetworkEventListener() = default;

    virtual void on_peer_connected(PeerId peer) = 0;
    virtual void on_peer_disconnected(PeerId peer) = 0;
    virtual void on_message_received(PeerId peer, const NetworkMessage& message) = 0;
};

/**
 * @brief Coordinates high-level networking concerns for the dedicated server.
 */
class NetworkManager {
public:
    using TransportPtr = std::unique_ptr<NetworkTransport>;

    explicit NetworkManager(NetworkConfig config = {}, TransportPtr transport = nullptr);

    void set_listener(NetworkEventListener* listener) noexcept { listener_ = listener; }

    void start();
    void update();
    void shutdown();

    void broadcast(const NetworkMessage& message);

    [[nodiscard]] std::size_t connection_count() const noexcept { return peer_states_.size(); }

private:
    void handle_event(const TransportEvent& event);

    NetworkConfig config_;
    TransportPtr transport_;
    std::unordered_map<PeerId, bool> peer_states_{};
    NetworkEventListener* listener_{nullptr};
    bool running_{false};
};

}  // namespace mmocore::engine::server::network
