#pragma once

#include "mmocore/engine/server/network/message.hpp"

#include <optional>
#include <queue>

namespace mmocore::engine::server::network {

/**
 * @brief Events emitted by the transport to inform higher-level systems about network activity.
 */
struct TransportEvent {
    enum class Type {
        ClientConnected,
        ClientDisconnected,
        MessageReceived
    };

    Type type{};
    PeerId peer{};
    std::optional<NetworkMessage> message{};
};

/**
 * @brief Abstract transport responsible for performing the low-level I/O.
 */
class NetworkTransport {
public:
    virtual ~NetworkTransport() = default;

    virtual void start() = 0;
    virtual void update() = 0;
    virtual void shutdown() = 0;

    virtual void send(PeerId peer, const NetworkMessage& message) = 0;

    [[nodiscard]] virtual bool has_event() const = 0;
    [[nodiscard]] virtual TransportEvent pop_event() = 0;
};

/**
 * @brief Development-time loopback transport that avoids real sockets.
 */
class LoopbackTransport final : public NetworkTransport {
public:
    LoopbackTransport();

    void start() override;
    void update() override;
    void shutdown() override;
    void send(PeerId peer, const NetworkMessage& message) override;

    [[nodiscard]] bool has_event() const override;
    [[nodiscard]] TransportEvent pop_event() override;

    void simulate_connect(PeerId peer);
    void simulate_disconnect(PeerId peer);

private:
    bool running_{false};
    std::queue<TransportEvent> events_{};
};

}  // namespace mmocore::engine::server::network
