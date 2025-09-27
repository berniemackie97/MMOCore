#pragma once

#include "mmocore/engine/server/server_application.hpp"

namespace mmocore::game::server {

/**
 * @brief Game-specific dedicated server application.
 */
class GameServerApplication final : public engine::server::ServerApplication {
public:
    GameServerApplication();

protected:
    void configure_network(engine::server::network::NetworkManager& manager) override;
    void on_startup() override;
    void on_server_tick(std::chrono::nanoseconds delta_time) override;
    void on_teardown() override;

    void handle_peer_connected(engine::server::network::PeerId peer) override;
    void handle_peer_disconnected(engine::server::network::PeerId peer) override;
    void handle_message_received(engine::server::network::PeerId peer,
                                 const engine::server::network::NetworkMessage& message) override;

private:
    std::chrono::nanoseconds heartbeat_accumulator_{std::chrono::nanoseconds::zero()};
};

}  // namespace mmocore::game::server
